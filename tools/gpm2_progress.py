"""Export an offline recovery atlas for the current GPM2 checkout."""

import argparse
import ast
import csv
from datetime import datetime, timezone
from hashlib import sha256
import json
from pathlib import Path
import re
import subprocess
import sys
from tempfile import NamedTemporaryFile

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.analyze_baseline import SHA256

ASSETS = Path(__file__).with_name("progress")
ORACLE = Path("GPM2/GPM2.EXE")
INVENTORY = Path("analysis/ghidra/baseline-initial/exports")
ROADMAP = Path("docs/ROADMAP.md")
PINS = Path("tests/test_community_claims.py")
NATIVE = Path("tests/native/m5_sim_test.c")
NATIVE_TEST = re.compile(r"^static void (test_\w+)\(void\)\s*\{(.*?)^\}", re.M | re.S)


def oracle_inventory(root):
    if sha256((root / ORACLE).read_bytes()).hexdigest() != SHA256:
        raise ValueError(f"{ORACLE.as_posix()} does not match the pinned 1.02b executable")
    program = (root / INVENTORY / "program.txt").read_text(encoding="utf-8").splitlines()
    if f"sha256={SHA256}" not in program or "image_base=00400000" not in program:
        raise ValueError("The Ghidra baseline does not identify the pinned 1.02b executable")
    with (root / INVENTORY / "functions.tsv").open(encoding="utf-8", newline="") as stream:
        return read_inventory(stream)


def read_inventory(stream):
    table = csv.DictReader(stream, delimiter="\t", quoting=csv.QUOTE_NONE)
    if not {"entry_va", "body_bytes"}.issubset(table.fieldnames or []):
        raise ValueError("Expected entry_va and body_bytes in functions.tsv")
    inventory = {}
    for line, row in enumerate(table, start=2):
        va = (row["entry_va"] or "").lower()
        size = row["body_bytes"] or ""
        if not re.fullmatch(r"[0-9a-f]{8}", va) or va in inventory or not re.fullmatch(r"[0-9]+", size):
            raise ValueError(f"Invalid or duplicate function at line {line} of functions.tsv")
        inventory[va] = int(size)
    if not inventory:
        raise ValueError("functions.tsv is empty")
    return dict(sorted(inventory.items()))


def byte_tests(text):
    return {
        member.name
        for node in ast.parse(text).body
        if isinstance(node, ast.ClassDef) and node.name == "CommunityClaimEvidenceTests"
        for member in node.body
        if isinstance(member, ast.FunctionDef) and member.name.startswith("test_")
    }


def native_tests(text):
    main = re.search(r"^int main\(void\) \{(.*?)^\}", text, re.M | re.S)
    invoked = set(re.findall(r"^    (test_\w+)\(\);", main[1], re.M)) if main else set()
    tests = {}
    for match in re.finditer(r"^static void (test_\w+)\(void\)\s*\{", text, re.M):
        depth = 1
        pos = match.end()
        while pos < len(text) and depth:
            if text[pos] == "{":
                depth += 1
            elif text[pos] == "}":
                depth -= 1
            pos += 1
        if depth == 0:
            tests[match[1]] = text[match.end():pos - 1]
    return {name: body for name, body in tests.items() if name in invoked}


def implementation_definition_pattern(symbol):
    return rf"[\w\s\*]+{re.escape(symbol)}\([^{{;]*\)\s*\{{"


def implementation_defines_symbol(implementation, symbol):
    needle = symbol + "("
    pos = implementation.find(needle)
    while pos != -1:
        if pos == 0 or not (implementation[pos - 1].isalnum() or implementation[pos - 1] == "_"):
            line_start = implementation.rfind("\n", 0, pos) + 1
            prefix = implementation[line_start:pos]
            if re.fullmatch(r"[\w\s\*]*", prefix) and re.search(r"[A-Za-z_]", prefix):
                depth = 1
                scan = pos + len(needle)
                while scan < len(implementation) and depth:
                    if implementation[scan] == "(":
                        depth += 1
                    elif implementation[scan] == ")":
                        depth -= 1
                    scan += 1
                while scan < len(implementation) and implementation[scan].isspace():
                    scan += 1
                if depth == 0 and scan < len(implementation) and implementation[scan] == "{":
                    return True
        pos = implementation.find(needle, pos + 1)
    return False


def read_evidence(root, inventory, pins, native):
    records = json.loads((ASSETS / "evidence.json").read_text(encoding="utf-8"))
    implementations = {}
    for va, record in records.items():
        doc = Path("docs") / record["doc"]
        if va not in inventory or record["pin"] not in pins or not (root / doc).is_file():
            raise ValueError(f"Missing inventory entry, byte check or documentation for VA 0x{va}")
        if "source" in record:
            filename, symbol, test_name = record["source"]
            if filename not in implementations:
                implementations[filename] = (root / "src/game" / filename).read_text(encoding="utf-8")
            implementation = implementations[filename]
            call = rf"\b{re.escape(symbol)}\("
            if not implementation_defines_symbol(implementation, symbol) or not re.search(call, native.get(test_name, "")):
                raise ValueError(f"Missing C implementation or native test call for {symbol} (VA 0x{va})")
    return records


def read_roadmap(text):
    ladder = re.search(r"^## Ladder of proof\n(.*?)^## ", text, re.M | re.S)
    if not ladder:
        raise ValueError("Missing proof ladder in docs/ROADMAP.md")
    rungs = re.findall(r"^(\d+)\. \*\*(.*?)\*\* — (.+)$", ladder[1], re.M)
    milestones = []
    sections = re.split(r"^### (M\d+) — (.+)\n", text.split("\n## Working rules", 1)[0], flags=re.M)
    for number, heading, body in zip(sections[1::3], sections[2::3], sections[3::3]):
        heading, _, heading_status = heading.partition(" (")
        status = re.search(r"^Status \(([^)]+)\): (.+)$", body, re.M)
        milestones.append({
            "id": number, "title": heading,
            "status": (heading_status.rstrip(")") or (status[1] if status else "open")).capitalize(),
            "tasks": re.findall(r"^- (.+)$", body, re.M),
            "summary": status[2] if status else "",
        })
    if not rungs or not milestones:
        raise ValueError("Missing proof rungs or milestones in docs/ROADMAP.md")
    return [{"number": int(number), "title": title, "description": description}
            for number, title, description in rungs], milestones


def git(root, *args):
    return subprocess.run(["git", *args], cwd=root, check=True, capture_output=True,
                          encoding="utf-8").stdout


def check_history(root, head, current, captured_at):
    paths = [PINS.as_posix(), NATIVE.as_posix()]
    log = git(root, "log", "--first-parent", "--reverse", "--format=%H %cI", head, "--", *paths)
    history = []
    previous = None
    for line in log.splitlines():
        revision, date = line.split()
        tracked = git(root, "ls-tree", "-r", "--name-only", revision, "--", *paths).splitlines()
        pin_text, native_text = [git(root, "show", f"{revision}:{path}") if path in tracked else ""
                                 for path in paths]
        counts = {"byte_checks": len(byte_tests(pin_text)), "native_checks": len(native_tests(native_text))}
        if counts != previous:
            history.append({"revision": revision, "date": date, **counts})
            previous = counts
    if current != previous:
        history.append({"revision": None, "date": captured_at, **current})
    return history


def capture(root):
    inventory = oracle_inventory(root)
    pins = byte_tests((root / PINS).read_text(encoding="utf-8"))
    native = native_tests((root / NATIVE).read_text(encoding="utf-8"))
    evidence = read_evidence(root, inventory, pins, native)
    ladder, milestones = read_roadmap((root / ROADMAP).read_text(encoding="utf-8"))
    captured_at = datetime.now(timezone.utc).isoformat(timespec="seconds")
    revision = git(root, "rev-parse", "HEAD").strip()
    checks = {"byte_checks": len(pins), "native_checks": len(native)}
    metadata = json.dumps(inventory, separators=(",", ":"), sort_keys=True).encode()
    return {
        "captured_at": captured_at, "revision": revision,
        "oracle_sha256": SHA256, "inventory_sha256": sha256(metadata).hexdigest(),
        "inventory": list(inventory.items()), "evidence": evidence,
        "checks": checks, "history": check_history(root, revision, checks, captured_at),
        "ladder": ladder, "milestones": milestones,
    }


def render(data, repo_prefix):
    payload = json.dumps({**data, "repo_prefix": repo_prefix}, separators=(",", ":"), ensure_ascii=True)
    # The HTML parser treats script contents as raw text, including closing tags in JSON strings.
    payload = payload.replace("<", "\\u003c").replace(">", "\\u003e").replace("&", "\\u0026")
    template = (ASSETS / "index.html").read_text(encoding="utf-8")
    return (template.replace("/* ATLAS_CSS */", (ASSETS / "style.css").read_text(encoding="utf-8"))
            .replace("/* ATLAS_JS */", (ASSETS / "app.js").read_text(encoding="utf-8"))
            .replace("ATLAS_DATA", payload))


def export(root, output):
    data = capture(root)
    output = output.resolve()
    repo_prefix = None
    if output.is_relative_to(root):
        repo_prefix = "../" * len(output.relative_to(root).parts)
    html = render(data, repo_prefix)
    output.mkdir(parents=True, exist_ok=True)
    target = output / "index.html"
    with NamedTemporaryFile(mode="w", encoding="utf-8", newline="\n", suffix=".tmp",
                            dir=output, delete=False) as temporary:
        pending = Path(temporary.name)
        try:
            temporary.write(html)
            temporary.close()
            pending.replace(target)
        finally:
            pending.unlink(missing_ok=True)
    return target


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT / "build/progress",
                        help="output directory (default: build/progress in this checkout)")
    args = parser.parse_args()
    try:
        print(export(ROOT, args.output))
    except (OSError, SyntaxError, ValueError, subprocess.CalledProcessError) as error:
        print(f"Progress atlas export failed: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
