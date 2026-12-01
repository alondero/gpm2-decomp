"use strict";

const el = id => document.getElementById(id);
const data = JSON.parse(el("atlas-data").textContent);
const format = new Intl.NumberFormat();
const dates = new Intl.DateTimeFormat(undefined, {
  year: "numeric", month: "short", day: "numeric", hour: "2-digit", minute: "2-digit",
});
const labels = { source: "C exercised", bytes: "Byte evidence", none: "No indexed evidence" };
const pinPath = "tests/test_community_claims.py";
const nativePath = "tests/native/m5_sim_test.c";
const bandSize = 0x10000;
const pageSize = 12;
const state = { rows: [], page: 0, selected: null };

function make(tag, text, className) {
  const node = document.createElement(tag);
  if (text !== undefined) node.textContent = text;
  if (className) node.className = className;
  return node;
}

function repoLink(path, label = path) {
  if (data.repo_prefix === null) return make("code", path);
  const link = make("a", label);
  link.href = data.repo_prefix + path;
  return link;
}

function clockTime(value) {
  const time = make("time", dates.format(new Date(value)));
  time.dateTime = value;
  return time;
}

function inlineMarkdown(node, text) {
  for (const piece of text.split(/(`[^`]+`|\*\*[^*]+\*\*)/)) {
    if (piece.startsWith("`") && piece.endsWith("`")) node.append(make("code", piece.slice(1, -1)));
    else if (piece.startsWith("**") && piece.endsWith("**")) node.append(make("strong", piece.slice(2, -2)));
    else node.append(piece);
  }
  return node;
}

const hex = value => `0x${value.toString(16).padStart(8, "0")}`;
const bandName = band => `${hex(band)}–${hex(band + bandSize - 1)}`;
const inventory = data.inventory.map(([va, bytes]) => {
  const evidence = data.evidence[va];
  const band = Math.floor(Number.parseInt(va, 16) / bandSize) * bandSize;
  const searchable = [va, evidence?.title, evidence?.area, evidence?.source?.[1]].join(" ").toLowerCase();
  return { va: `0x${va}`, bytes, band, evidence, searchable,
    kind: evidence ? (evidence.source ? "source" : "bytes") : "none" };
});

for (const band of new Set(inventory.map(row => row.band))) {
  el("band-filter").append(new Option(bandName(band), band));
}

el("captured").replaceWith(Object.assign(clockTime(data.captured_at), { id: "captured" }));
el("revision").textContent = `HEAD ${data.revision.slice(0, 8)}`;
el("inventory-total").textContent = format.format(inventory.length);
el("body-total").textContent = `${format.format(inventory.reduce((total, row) => total + row.bytes, 0))} function body bytes`;
el("byte-total").textContent = format.format(data.checks.byte_checks);
el("native-total").textContent = format.format(data.checks.native_checks);
const evidenceCount = Object.keys(data.evidence).length;
const evidencePercent = inventory.length ? evidenceCount / inventory.length * 100 : 0;
el("evidence-total").textContent = `${format.format(evidenceCount)} (${evidencePercent.toFixed(1)}%)`;
el("source-total").textContent = `${inventory.filter(row => row.kind === "source").length} entries with exercised C`;
el("oracle").textContent = data.oracle_sha256;
el("inventory-hash").textContent = data.inventory_sha256;
el("roadmap-link").replaceChildren(repoLink("docs/ROADMAP.md", "the project roadmap"));

for (const rung of data.ladder) {
  const item = make("li");
  item.value = rung.number;
  item.append(make("strong", rung.title), inlineMarkdown(make("p"), rung.description));
  el("ladder").append(item);
}

for (const milestone of data.milestones) {
  const detail = make("details");
  const summary = make("summary");
  const status = make("span", milestone.status, "milestone-status");
  status.classList.toggle("complete", milestone.status === "Complete");
  summary.append(make("code", milestone.id), milestone.title, status);
  const tasks = make("ul");
  for (const task of milestone.tasks) tasks.append(inlineMarkdown(make("li"), task));
  detail.append(summary, tasks);
  if (milestone.summary) detail.append(inlineMarkdown(make("p"), milestone.summary));
  el("milestones").append(detail);
}

const historyMax = Math.max(1, ...data.history.flatMap(point => [point.byte_checks, point.native_checks]));
for (const point of data.history) {
  const row = make("tr");
  const revision = make("th");
  revision.scope = "row";
  revision.append(point.revision ? make("code", point.revision.slice(0, 8)) : "Working tree", clockTime(point.date));
  row.append(revision);
  for (const [count, kind] of [[point.byte_checks, "bytes"], [point.native_checks, "source"]]) {
    const track = make("span", undefined, "bar-track");
    track.setAttribute("aria-hidden", "true");
    const bar = make("span", undefined, `bar ${kind}`);
    bar.style.width = `${count / historyMax * 100}%`;
    track.append(bar);
    const cell = make("td");
    cell.append(track, make("span", format.format(count), "bar-count mono"));
    row.append(cell);
  }
  el("history-rows").append(row);
}

function renderDetails() {
  const panel = el("details");
  const row = state.selected;
  if (!row) {
    const band = el("band-filter").value;
    panel.replaceChildren(make("h3", "Inspect a function"), make("p", band
      ? "Select a tile or a virtual address in the function index."
      : "Click the map or choose a VA range to zoom. Use the index to select a function directly."));
    return;
  }
  panel.replaceChildren(make("code", row.va, "eyebrow"), make("h3", row.evidence?.title ?? "Inventory entry"),
    make("p", `${format.format(row.bytes)} body bytes · ${labels[row.kind]}`));
  if (!row.evidence) return;
  const evidence = make("ul");
  const references = [[`docs/${row.evidence.doc}`, row.evidence.doc], [pinPath, "Oracle byte check", row.evidence.pin]];
  if (row.evidence.source) {
    const [file, symbol, nativeTest] = row.evidence.source;
    references.push([`src/game/${file}`, file, symbol], [nativePath, "Native check", nativeTest]);
  }
  for (const [path, label, symbol] of references) {
    const item = make("li");
    item.append(repoLink(path, label));
    if (symbol) item.append(make("code", symbol));
    evidence.append(item);
  }
  panel.append(make("p", row.evidence.area), evidence);
}

function renderTable() {
  const pages = Math.ceil(state.rows.length / pageSize);
  el("previous").disabled = state.page === 0;
  el("next").disabled = state.page + 1 >= pages;
  el("page").textContent = pages ? `Page ${format.format(state.page + 1)} of ${format.format(pages)}` : "No results";
  el("result-count").textContent = `${format.format(state.rows.length)} of ${format.format(inventory.length)} entries`;
  const body = el("functions");
  body.replaceChildren();
  for (const row of state.rows.slice(state.page * pageSize, (state.page + 1) * pageSize)) {
    const tr = make("tr", undefined, state.selected === row ? "selected" : "");
    const address = make("td");
    const button = make("button", row.va, "function-link mono");
    button.type = "button";
    button.setAttribute("aria-controls", "details");
    button.setAttribute("aria-pressed", String(state.selected === row));
    button.addEventListener("click", () => selectRow(row, true));
    address.append(button);
    tr.append(address, make("td", row.evidence?.title ?? "—"), make("td", row.evidence?.area ?? "—"),
      make("td", format.format(row.bytes), "number"), make("td", labels[row.kind]));
    body.append(tr);
  }
}

// Split consecutive entries around half the remaining weight. VA order stays stable within a band.
function layout(items, rect, place) {
  if (items.length === 0) return;
  if (items.length === 1) {
    place(items[0], rect);
    return;
  }
  const total = items.reduce((sum, item) => sum + item.bytes, 0);
  let split = 1;
  let first = items[0].bytes;
  while (split < items.length - 1 && Math.abs(total / 2 - first - items[split].bytes) < Math.abs(total / 2 - first)) {
    first += items[split++].bytes;
  }
  const { x, y, w, h } = rect;
  const ratio = first / total;
  if (w >= h) {
    layout(items.slice(0, split), { x, y, w: w * ratio, h }, place);
    layout(items.slice(split), { x: x + w * ratio, y, w: w * (1 - ratio), h }, place);
  } else {
    layout(items.slice(0, split), { x, y, w, h: h * ratio }, place);
    layout(items.slice(split), { x, y: y + h * ratio, w, h: h * (1 - ratio) }, place);
  }
}

const canvas = el("map");
const ctx = canvas.getContext("2d");
let hitRegions = [];

function renderMap() {
  const bounds = canvas.getBoundingClientRect();
  const scale = window.devicePixelRatio || 1;
  canvas.width = Math.round(bounds.width * scale);
  canvas.height = Math.round(bounds.height * scale);
  ctx.setTransform(scale, 0, 0, scale, 0, 0);
  const style = getComputedStyle(document.documentElement);
  const colors = Object.fromEntries(["source", "bytes", "none", "map-gap", "text", "inset"]
    .map(key => [key, style.getPropertyValue(`--${key}`).trim()]));
  const groups = new Map();
  for (const row of state.rows) {
    if (row.bytes === 0) continue;
    if (!groups.has(row.band)) groups.set(row.band, { band: row.band, bytes: 0, rows: [] });
    const group = groups.get(row.band);
    group.rows.push(row);
    group.bytes += row.bytes;
  }
  const zoomed = Boolean(el("band-filter").value);
  hitRegions = [];
  el("map-empty").hidden = groups.size > 0;
  ctx.fillStyle = colors["map-gap"];
  ctx.fillRect(0, 0, bounds.width, bounds.height);
  layout([...groups.values()], { x: 0, y: 0, w: bounds.width, h: bounds.height }, (group, rect) => {
    const { x, y, w, h } = rect;
    const gutter = zoomed ? 0 : Math.min(2, w / 5, h / 5);
    const header = !zoomed && w >= 95 && h >= 46 ? 19 : 0;
    const content = { x: x + gutter, y: y + gutter + header, w: w - gutter * 2, h: h - gutter * 2 - header };
    if (header) {
      ctx.fillStyle = colors.inset;
      ctx.fillRect(content.x, y + gutter, content.w, header);
      ctx.fillStyle = colors.text;
      ctx.font = "11px monospace";
      ctx.fillText(hex(group.band), content.x + 5, y + gutter + 13);
    }
    if (!zoomed) hitRegions.push({ rect, group });
    layout(group.rows, content, (row, tile) => {
      const gap = Math.min(0.5, tile.w / 6, tile.h / 6);
      ctx.fillStyle = colors[row.kind];
      ctx.fillRect(tile.x + gap, tile.y + gap, tile.w - gap * 2, tile.h - gap * 2);
      if (zoomed) hitRegions.push({ rect: tile, row });
      if (row === state.selected && tile.w > 3 && tile.h > 3) {
        ctx.strokeStyle = colors.text;
        ctx.lineWidth = 2;
        ctx.strokeRect(tile.x + 1, tile.y + 1, tile.w - 2, tile.h - 2);
      }
    });
  });
}

function regionAt({ offsetX, offsetY }) {
  return hitRegions.find(({ rect: { x, y, w, h } }) => offsetX >= x && offsetX < x + w && offsetY >= y && offsetY < y + h);
}

canvas.addEventListener("pointermove", event => {
  const hit = regionAt(event);
  const tooltip = el("tooltip");
  tooltip.hidden = !hit;
  canvas.style.cursor = hit ? "pointer" : "default";
  if (!hit) return;
  tooltip.textContent = hit.row
    ? `${hit.row.va} · ${hit.row.evidence?.title ?? labels.none}`
    : `${bandName(hit.group.band)} · ${format.format(hit.group.rows.length)} functions`;
  tooltip.style.left = `${Math.max(0, Math.min(event.offsetX + 12, canvas.clientWidth - tooltip.offsetWidth - 5))}px`;
  tooltip.style.top = `${Math.max(0, Math.min(event.offsetY + 12, canvas.clientHeight - tooltip.offsetHeight - 5))}px`;
});
canvas.addEventListener("pointerleave", () => { el("tooltip").hidden = true; });
canvas.addEventListener("click", event => {
  const hit = regionAt(event);
  if (hit?.row) selectRow(hit.row);
  if (hit?.group) {
    el("band-filter").value = hit.group.band;
    applyFilters();
  }
});

function selectRow(row, restoreFocus = false) {
  state.selected = row;
  const index = state.rows.indexOf(row);
  state.page = Math.floor(index / pageSize);
  renderTable();
  renderDetails();
  renderMap();
  if (restoreFocus) {
    el("functions").querySelector(".selected button").focus({ preventScroll: true });
    el("details").scrollIntoView({ block: "nearest" });
  }
}

function applyFilters() {
  const terms = el("search").value.toLowerCase().trim().split(/\s+/).map(term => term.replace(/^(?:0x|fun_)/, ""));
  const band = el("band-filter").value;
  const kind = el("evidence-filter").value;
  state.rows = inventory.filter(row => (!band || row.band === Number(band)) &&
    (kind === "all" || (kind === "indexed" ? row.evidence : row.kind === kind)) &&
    terms.every(term => row.searchable.includes(term)));
  state.page = 0;
  if (!state.rows.includes(state.selected)) state.selected = null;
  el("tooltip").hidden = true;
  renderTable();
  renderDetails();
  renderMap();
}

el("search").addEventListener("input", applyFilters);
el("band-filter").addEventListener("change", applyFilters);
el("evidence-filter").addEventListener("change", applyFilters);
el("reset").addEventListener("click", () => {
  el("search").value = "";
  el("band-filter").value = "";
  el("evidence-filter").value = "all";
  state.selected = null;
  applyFilters();
});
el("previous").addEventListener("click", () => { state.page -= 1; renderTable(); });
el("next").addEventListener("click", () => { state.page += 1; renderTable(); });

function setTheme(theme) {
  const light = theme === "light";
  document.documentElement.dataset.theme = light ? "light" : "dark";
  el("theme").textContent = light ? "Dark theme" : "Light theme";
}

try { setTheme(localStorage.getItem("gpm2-atlas-theme")); } catch { setTheme("dark"); }
el("theme").addEventListener("click", () => {
  const theme = document.documentElement.dataset.theme === "light" ? "dark" : "light";
  setTheme(theme);
  try { localStorage.setItem("gpm2-atlas-theme", theme); } catch { /* File storage may be disabled. */ }
  renderMap();
});
new ResizeObserver(renderMap).observe(canvas);
applyFilters();
