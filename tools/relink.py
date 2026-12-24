"""Relink byte-matched game objects with the original Visual C++ 2.0 linker.

The harness merges the one-function objects into larger COFF objects (the 1994
linker cannot pass 2,277 separate objects), generates data and post-game tail
objects, invokes toolchain/msvc20/BIN/link.exe, and compares .text with the
oracle. Generated files stay in build/relink/.
"""
import argparse
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402
from tools.pe_inventory import PEImage  # noqa: E402

OUT = ROOT / "build" / "relink"
GAME_TEXT_START = 0x00401000
IMPORT_THUNK_START = match.IMPORT_THUNK_START
FINAL_GAME_FUNCTION = 0x00539830
REL_DIR32 = 6
REL_DIR32NB = 7
REL_REL32 = 0x14
IMAGE_SCN_CNT_CODE = 0x20
TEXT_FLAGS = 0x60500020          # code, execute/read, 16-byte alignment
THUNK_TEXT_FLAGS = 0x60200020    # byte-packed even alignment, but not COMDAT
DATA_FLAGS = 0xC0300040
RDATA_FLAGS = 0x40400040
BSS_FLAGS = 0xC0300080
VA_DECORATED = re.compile(r"_([0-9a-fA-F]{8})(@\d+)?$")


def read_coff(path):
    """Parse the parts of an x86 COFF object needed by the merger."""
    data = Path(path).read_bytes()
    machine, section_count, _timestamp, symbol_offset, symbol_count, optional, _chars = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x14C:
        raise ValueError("%s is not an x86 COFF object" % path)
    strings = symbol_offset + symbol_count * 18
    sections = []
    for index in range(section_count):
        pos = 20 + optional + index * 40
        name = data[pos:pos + 8].rstrip(b"\0").decode("latin1")
        _vsize, _vaddr, raw_size, raw_offset, reloc_offset, _lineoff, reloc_count, _lines, flags = struct.unpack_from(
            "<IIIIIIHHI", data, pos + 8)
        relocs = [struct.unpack_from("<IIH", data, reloc_offset + entry * 10) for entry in range(reloc_count)] if reloc_offset else []
        sections.append({
            "number": index + 1, "name": name,
            "data": data[raw_offset:raw_offset + raw_size] if raw_offset else b"",
            "size": raw_size, "relocations": relocs, "flags": flags,
            "code": bool(flags & IMAGE_SCN_CNT_CODE),
        })
    symbols = []
    index = 0
    while index < symbol_count:
        pos = symbol_offset + index * 18
        raw, value, section, kind, storage, aux = struct.unpack_from("<8sIhHBB", data, pos)
        if raw[:4] == b"\0\0\0\0":
            start = strings + struct.unpack_from("<I", raw, 4)[0]
            name = data[start:data.index(b"\0", start)].decode("latin1")
        else:
            name = raw.rstrip(b"\0").decode("latin1")
        symbols.append({"index": index, "name": name, "value": value, "section": section,
                        "type": kind, "storage": storage, "aux": aux})
        index += 1 + aux
    return {"path": Path(path), "sections": sections, "symbols": symbols,
            "by_index": {entry["index"]: entry for entry in symbols}}


def write_coff(path, sections, symbols):
    """Write a simple x86 COFF object with no auxiliary symbol records."""
    cursor = 20 + len(sections) * 40
    for section in sections:
        section["raw_offset"] = cursor if section["data"] else 0
        if section["data"]:
            cursor += len(section["data"])
        section["reloc_offset"] = cursor if section["relocations"] else 0
        cursor += 10 * len(section["relocations"])
        if len(section["relocations"]) > 0xFFFF:
            raise ValueError("%s has more than 65535 relocations" % section["name"])
    symbol_offset = cursor
    symbol_table = bytearray()
    string_table = bytearray(b"\0\0\0\0")
    string_offsets = {}
    for symbol in symbols:
        encoded = symbol["name"].encode("latin1") + b"\0"
        if len(encoded) <= 9:
            raw = encoded[:-1] + b"\0" * (9 - len(encoded))
        else:
            if encoded not in string_offsets:
                string_offsets[encoded] = len(string_table)
                string_table.extend(encoded)
            raw = b"\0\0\0\0" + struct.pack("<I", string_offsets[encoded])
        symbol_table.extend(raw)
        symbol_table.extend(struct.pack("<IhHBB", symbol["value"], symbol["section"], symbol["type"], symbol["storage"], 0))
    struct.pack_into("<I", string_table, 0, len(string_table))

    output = bytearray(struct.pack("<HHIIIHH", 0x14C, len(sections), 0, symbol_offset, len(symbols), 0, 0))
    for section in sections:
        name = section["name"].encode("latin1")
        if len(name) > 8:
            raise ValueError("section name is longer than eight bytes: " + section["name"])
        output.extend(name + b"\0" * (8 - len(name)))
        output.extend(struct.pack("<IIIIIIHHI", 0, 0, section["size"], section["raw_offset"],
                                  section["reloc_offset"], 0, len(section["relocations"]), 0, section["flags"]))
    for section in sections:
        if section["data"]:
            output.extend(section["data"])
        for site, symbol_index, kind in section["relocations"]:
            output.extend(struct.pack("<IIH", site, symbol_index, kind))
    output.extend(symbol_table)
    output.extend(string_table)
    Path(path).write_bytes(output)


def va_and_decoration(name):
    found = VA_DECORATED.search(name)
    if found:
        return int(found.group(1), 16), found.group(2) or ""
    va = match.symbol_va(name)
    decoration = re.search(r"@\d+$", name)
    return (va, decoration.group(0) if decoration else "") if va is not None else (None, None)


def archive_objects(path):
    data = Path(path).read_bytes()
    if data[:8] != b"!<arch>\n":
        return
    pos = 8
    while pos + 60 <= len(data):
        try:
            size = int(data[pos + 48:pos + 58].decode("latin1").strip())
        except ValueError:
            break
        payload = data[pos + 60:pos + 60 + size]
        if len(payload) >= 20 and struct.unpack_from("<H", payload, 0)[0] == 0x14C:
            yield payload
        pos += 60 + size + (size % 2)


def archive_symbols(path):
    names = set()
    for payload in archive_objects(path) or []:
        try:
            obj = match.CoffObject(payload)
        except (ValueError, struct.error, IndexError):
            continue
        names.update(symbol["name"] for symbol in obj.symbols.values())
    return names


def linker_path():
    return ROOT / "toolchain" / "msvc20" / "BIN" / "link.exe"


def library_path(name):
    return ROOT / "toolchain" / "msvc20" / "LIB" / name


def build_import_libraries(out):
    """Generate the two SDK import libraries missing from MSVC 2.0."""
    directory = out / "imports"
    directory.mkdir(parents=True, exist_ok=True)
    definitions = {
        # WinG's hint values are the zero-based positions in its ten-export table.
        "wing32": ["WinGBitBlt", "WinGCreateBitmap", "WinGCreateDC", "WinGCreateHalftoneBrush",
                   "WinGCreateHalftonePalette", "WinGGetDIBColorTable", "WinGGetDIBPointer",
                   "WinGRecommendDIBFormat", "WinGSetDIBColorTable", "WinGStretchBlt"],
        # Ordinal-only exports reproduce DPLAYX.dll's ordinal-only imports.
        "dplayx": ["DirectPlayCreate @1", "DirectPlayEnumerateA @2"],
    }
    result = {}
    for stem, exports in definitions.items():
        library = directory / (stem + ".lib")
        definition = directory / (stem + ".def")
        definition.write_text("LIBRARY %s\nEXPORTS\n%s\n" % (stem.upper(), "\n".join(exports)), encoding="ascii")
        command = [str(linker_path()), "-lib", "/nologo", "-def:" + str(definition), "-out:" + str(library)]
        done = subprocess.run(command, capture_output=True, text=True, errors="replace")
        if done.returncode != 0 or not library.is_file():
            raise RuntimeError("could not build %s:\n%s%s" % (library, done.stdout, done.stderr))
        result[stem] = library
    return result


def import_symbol_maps(import_libraries):
    """Map oracle import names to decorated symbols available in our libraries."""
    libraries = dict(import_libraries)
    for name in ("USER32.LIB", "WINMM.LIB", "KERNEL32.LIB", "COMDLG32.LIB", "SHELL32.LIB", "MSVCRT.LIB", "GDI32.LIB"):
        libraries[name[:-4].lower()] = library_path(name)
    imp, direct = {}, {}
    for stem, path in libraries.items():
        for name in archive_symbols(path) if Path(path).is_file() else set():
            if name.startswith("__imp__"):
                imp.setdefault(name[7:].split("@")[0], name)
            elif name.startswith("_"):
                direct.setdefault(name[1:].split("@")[0], name)
    imp.setdefault("Ordinal_1", "__imp__DirectPlayCreate")
    imp.setdefault("Ordinal_2", "__imp__DirectPlayEnumerateA")
    direct.setdefault("Ordinal_1", "_DirectPlayCreate")
    direct.setdefault("Ordinal_2", "_DirectPlayEnumerateA")
    return imp, direct


def period_import_libraries(generated):
    """The nine import libraries in the oracle's descriptor order."""
    return {
        "USER32.dll": library_path("USER32.LIB"),
        "WINMM.dll": library_path("WINMM.LIB"),
        "KERNEL32.dll": library_path("KERNEL32.LIB"),
        "comdlg32.dll": library_path("COMDLG32.LIB"),
        "WING32.dll": generated["wing32"],
        "SHELL32.dll": library_path("SHELL32.LIB"),
        "MSVCRT20.dll": library_path("MSVCRT.LIB"),
        "GDI32.dll": library_path("GDI32.LIB"),
        "DPLAYX.dll": generated["dplayx"],
    }


def coff_section_named(parsed, name):
    number = next((symbol["section"] for symbol in parsed.symbols.values()
                   if symbol["name"] == name and symbol["section"] > 0), None)
    return parsed.sections[number - 1] if number else None


def import_member_contents(libraries):
    """Read hint/name strings and ordinal values from period import-library members."""
    function_names = {}
    dll_names = {}
    ordinals = {}
    for dll, path in libraries.items():
        for payload in archive_objects(path) or []:
            try:
                parsed = match.CoffObject(payload)
            except (ValueError, struct.error, IndexError):
                continue
            imported = next((symbol for symbol in parsed.symbols.values()
                             if symbol["name"].startswith("__imp__") and symbol["section"] > 0), None)
            if imported is not None:
                base = imported["name"][len("__imp__"):].split("@")[0]
                name_section = coff_section_named(parsed, ".idata$6")
                table_section = coff_section_named(parsed, ".idata$4")
                if name_section is not None and name_section["data"]:
                    function_names[(dll, base)] = bytes(name_section["data"])
                elif table_section is not None and len(table_section["data"]) >= 4:
                    ordinals[(dll, base)] = struct.unpack_from("<I", table_section["data"], 0)[0]
            descriptor = next((symbol for symbol in parsed.symbols.values()
                               if symbol["name"].endswith("_IMPORT_DESCRIPTOR") and not symbol["name"].startswith("\x7f")
                               and symbol["section"] > 0), None)
            if descriptor is not None:
                name_section = coff_section_named(parsed, ".idata$6")
                if name_section is not None:
                    dll_names[dll] = bytes(name_section["data"])
    return {"functions": function_names, "dlls": dll_names, "ordinals": ordinals}


def oracle_import_layout(image):
    """Read ordering facts, rather than bytes, from the oracle's import table."""
    section, raw = oracle_section_bytes(image, ".idata")
    base = section["rva"]
    imports = image.imports()
    entries = {}
    name_items = []
    for index, dll_imports in enumerate(imports):
        dll = dll_imports["dll"]
        descriptor = index * 20
        lookup = struct.unpack_from("<I", raw, descriptor)[0]
        dll_name_rva = struct.unpack_from("<I", raw, descriptor + 12)[0]
        name_items.append({"offset": dll_name_rva - base, "kind": "dll", "dll": dll, "name": None})
        rows = []
        for entry_index, entry in enumerate(dll_imports["entries"]):
            name = entry.get("name")
            key = name or "Ordinal_%d" % entry["ordinal"]
            rows.append({"name": name, "key": key, "ordinal": entry.get("ordinal")})
            if name is not None:
                value = struct.unpack_from("<I", raw, lookup - base + entry_index * 4)[0]
                name_items.append({"offset": value - base, "kind": "func", "dll": dll, "name": name})
        entries[dll] = rows
    name_items.sort(key=lambda item: item["offset"])
    memory_order = [item["dll"] for item in sorted(imports, key=lambda dll_imports: dll_imports["entries"][0]["va"])]
    return {"descriptor_order": [item["dll"] for item in imports], "memory_order": memory_order,
            "entries": entries, "name_items": name_items, "raw": raw}


def normalize_external(name, oracle, imp_symbols, direct_symbols):
    """Rewrite Ghidra/address import names into linker-visible names."""
    va, decoration = va_and_decoration(name)
    if va is not None:
        if oracle.section_name(va) == ".idata" and va in oracle.import_names:
            imported = oracle.import_names[va]
            if imported in imp_symbols:
                return imp_symbols[imported]
        if va == 0x00720510:
            return "__imp__DirectPlayCreate"
        if va == 0x00720514:
            return "__imp__DirectPlayEnumerateA"
        if va in oracle.thunk_names:
            return "_" + oracle.thunk_names[va] + decoration
        if va == 0x0053A048:
            return "_DirectPlayEnumerateA"
        if va == 0x0053A04E:
            return "_DirectPlayCreate"
    if name.startswith("_WinG"):
        return re.sub(r"@\d+$", "", name)
    if name.startswith("__imp___WinG"):
        return re.sub(r"@\d+$", "", name)
    if name.startswith("__imp__"):
        base = name[7:].split("@")[0]
        if base in imp_symbols:
            return imp_symbols[base]
    elif name.startswith("_"):
        # C sources call imported APIs by their ordinary names, often without
        # the 1994 stdcall decoration. Use the exact symbol supplied by the
        # period import libraries; the tail object then places that symbol at
        # the oracle's packed import-thunk address.
        base = name[1:].split("@")[0]
        if base in direct_symbols:
            return direct_symbols[base]
    return name


def exact_source_selection(session):
    """Choose one exact source per game function: C first, scaffold otherwise."""
    c_exact = {}
    for path in match.source_files():
        if match.read_stamp(path) != "exact":
            continue
        for va in match.defined_function_vas([path]):
            c_exact[va] = path
    scaffolds = {}
    for path in match.scaffold_files():
        for va in match.defined_function_vas([path]):
            scaffolds[va] = path
    missing, selected = [], []
    for va in session.game_functions():
        path = c_exact.get(va) or scaffolds.get(va)
        if path is None:
            missing.append(va)
        else:
            selected.append((va, path))
    if missing:
        raise RuntimeError("no exact C source or scaffold for: " + ", ".join("0x%08x" % va for va in missing[:10]))
    return selected


def compile_selected(selected):
    paths = sorted({path for _, path in selected})
    _kind, _description, compiled = match.compile_sources(paths)
    errors = {path: outcome for path, outcome in compiled.items() if isinstance(outcome, str)}
    if errors:
        first = next(iter(errors))
        raise RuntimeError("%s did not compile: %s" % (first, errors[first].splitlines()[0]))
    return compiled


class Merger:
    """Merge one-function objects into ordered multi-function COFF objects."""

    def __init__(self, session, imp_symbols, direct_symbols, defined_names):
        self.session = session
        self.oracle = session.oracle
        self.imp_symbols = imp_symbols
        self.direct_symbols = direct_symbols
        self.defined_names = defined_names
        self.named_symbols = session.table
        self.thunk_vas = {name: va for va, name in session.oracle.thunk_names.items()}
        self.import_vas = {name: va for va, name in session.oracle.import_names.items()}
        self.import_vas["DirectPlayCreate"] = 0x00720510
        self.import_vas["DirectPlayEnumerateA"] = 0x00720514
        self.import_symbols = {}
        self.literal_names = {}
        self.literal_addresses = {}
        self.literal_bytes = {}
        self.literal_counter = 0
        self.label_counter = 0
        self.needed_data_symbols = {}
        self.tail_symbols = {}
        self.warnings = []

    def literal_symbol(self, target_va):
        if target_va not in self.literal_names:
            name = "$S%06X" % self.literal_counter
            self.literal_counter += 1
            self.literal_names[target_va] = name
            self.literal_addresses[name] = target_va
        return self.literal_names[target_va]

    def label_symbol(self):
        name = "$L%06X" % self.label_counter
        self.label_counter += 1
        return name

    def static_target_va(self, function_va, code, site):
        addend = struct.unpack_from("<I", code, site)[0]
        oracle_word = self.oracle.read(function_va + site, 4)
        if oracle_word is None or len(oracle_word) < 4:
            return None
        return (struct.unpack_from("<I", oracle_word)[0] - addend) & 0xFFFFFFFF

    def merge_chunk(self, items, output_path):
        """Write one merged object. items are (function va, object path)."""
        first_va = items[0][0]
        layouts = []
        for va, object_path in items:
            parsed = read_coff(object_path)
            code_section = next(section for section in parsed["sections"] if section["code"])
            code = bytes(code_section["data"][:code_section["size"]])
            length = len(code)
            if va == FINAL_GAME_FUNCTION:
                length = IMPORT_THUNK_START - va
                code = code[:length].ljust(length, b"\xcc")
            layouts.append((va, object_path, parsed, code_section, code, va - first_va, length))

        end = max(base + length for _va, _path, _parsed, _section, _code, base, length in layouts)
        merged = bytearray(b"\xcc" * end)
        relocations = []
        symbols = [{"name": ".text", "value": 0, "section": 1, "type": 0, "storage": 3}]
        indices = {}
        functions = {}

        def add_symbol(name, value, section, kind, storage):
            symbols.append({"name": name, "value": value, "section": section, "type": kind, "storage": storage})
            return len(symbols) - 1

        def add_external(name):
            key = ("external", name)
            if key in indices:
                return indices[key]
            if name in functions:
                return functions[name]
            index = add_symbol(name, 0, 0, 0, 2)
            indices[key] = index
            return index

        for va, _path, parsed, code_section, _code, base, length in layouts:
            function_symbol = next((symbol for symbol in parsed["symbols"]
                                    if symbol["section"] == code_section["number"] and match.symbol_va(symbol["name"]) == va), None)
            if function_symbol is not None:
                functions[function_symbol["name"]] = add_symbol(function_symbol["name"], base, 1, 0x20, 2)

        for item_index, (va, object_path, parsed, code_section, code, base, length) in enumerate(layouts):
            if item_index + 1 < len(layouts) and base + length > layouts[item_index + 1][5]:
                self.warnings.append("%s overlaps next oracle function" % object_path.name)
            merged[base:base + length] = code
            local_symbol_map = {}
            data_symbol_map = {}
            for site, old_index, kind in code_section["relocations"]:
                if site >= length:
                    continue
                symbol = parsed["by_index"][old_index]
                target_section = parsed["sections"][symbol["section"] - 1] if symbol["section"] > 0 else None
                if symbol["section"] == 0:
                    original_va, _decoration = va_and_decoration(symbol["name"])
                    if original_va in self.defined_names:
                        # C and assembly objects do not use identical names for
                        # the same oracle function (notably stdcall suffixes).
                        # Relocations only care about the target, so use the
                        # defining object's exact public symbol as canonical.
                        name = self.defined_names[original_va]
                    else:
                        name = normalize_external(symbol["name"], self.oracle, self.imp_symbols, self.direct_symbols)
                    new_index = functions.get(name) or add_external(name)
                    if name in self.named_symbols:
                        # Names the compiler itself refers to, such as its stack probe.
                        original_va = self.named_symbols[name]
                        if original_va >= IMPORT_THUNK_START and self.oracle.section_name(original_va) == ".text":
                            self.tail_symbols[name] = original_va
                    data_va, _ = va_and_decoration(name)
                    if name.startswith("__imp__"):
                        import_base = name[7:].split("@")[0]
                        if original_va is not None and self.oracle.section_name(original_va) == ".idata":
                            self.import_symbols[name] = original_va
                        elif import_base in self.import_vas:
                            self.import_symbols[name] = self.import_vas[import_base]
                    elif original_va is not None and original_va >= IMPORT_THUNK_START and self.oracle.section_name(original_va) == ".text":
                        self.tail_symbols[name] = original_va
                    elif name.startswith("_"):
                        import_base = name[1:].split("@")[0]
                        if import_base in self.thunk_vas:
                            self.tail_symbols[name] = self.thunk_vas[import_base]
                    if data_va is not None and self.oracle.section_name(data_va) in (".bss", ".rdata", ".data"):
                        self.needed_data_symbols[name] = data_va
                elif target_section is not None and target_section["code"]:
                    if old_index not in local_symbol_map:
                        local_symbol_map[old_index] = add_symbol(self.label_symbol(), base + symbol["value"], 1,
                                                                 symbol["type"], symbol["storage"])
                    new_index = local_symbol_map[old_index]
                elif target_section is not None:
                    # A compiler-private literal. Retarget it to the matching
                    # oracle address; the generated data object defines it.
                    if old_index not in data_symbol_map:
                        target_va = self.static_target_va(va, code, site)
                        if target_va is None or self.oracle.section_name(target_va) not in (".data", ".rdata"):
                            self.warnings.append("%s: cannot place static data symbol %s at +0x%x" %
                                                 (object_path.name, symbol["name"], site))
                            target_va = 0
                        name = self.literal_symbol(target_va)
                        stop = min((item["value"] for item in parsed["symbols"] if item["section"] == symbol["section"]
                                    and item["value"] > symbol["value"]), default=target_section["size"])
                        content = target_section["data"][symbol["value"]:stop]
                        if len(content) > len(self.literal_bytes.get(target_va, b"")):
                            self.literal_bytes[target_va] = content
                        data_symbol_map[old_index] = add_external(name)
                    new_index = data_symbol_map[old_index]
                else:
                    self.warnings.append("%s: unsupported relocation target %s at +0x%x" %
                                         (object_path.name, symbol["name"], site))
                    continue
                relocations.append((base + site, new_index, kind))

        sections = [{"name": ".text", "data": bytes(merged), "size": len(merged), "flags": TEXT_FLAGS,
                     "relocations": sorted(relocations)}]
        write_coff(output_path, sections, symbols)
        return {"path": output_path, "functions": len(items), "bytes": len(merged), "relocations": len(relocations),
                "symbols": len(symbols), "first": items[0][0], "last": items[-1][0]}


def defined_function_names(compiled, selected):
    """Map each oracle function address to the exact public symbol its object defines."""
    result = {}
    for va, path in selected:
        parsed = read_coff(compiled[path])
        code_section = next(section for section in parsed["sections"] if section["code"])
        found = next((symbol for symbol in parsed["symbols"]
                      if symbol["section"] == code_section["number"] and match.symbol_va(symbol["name"]) == va), None)
        if found is not None:
            result[va] = found["name"]
    return result


def build_game_objects(session, compiled, selected, out, imp_symbols, direct_symbols, chunk_functions):
    merger = Merger(session, imp_symbols, direct_symbols, defined_function_names(compiled, selected))
    objects = []
    for start in range(0, len(selected), chunk_functions):
        chunk = selected[start:start + chunk_functions]
        output = out / ("game-%03d.obj" % len(objects))
        objects.append(merger.merge_chunk([(va, compiled[path]) for va, path in chunk], output))
    return objects, merger


def oracle_section_bytes(image, name):
    section = next(section for section in image.sections if section["name"] == name)
    return section, image.data[section["raw_offset"]:section["raw_offset"] + section["virtual_size"]]


def data_object_path(out):
    return out / "data.obj"


def build_data_object(session, merger, out):
    """Generate bss/rdata/data bytes and public data symbols at oracle offsets.

    The bytes come from src/data/ and from the literals in src/match/; only what neither gives is copied from the oracle.
    """
    from tools import match_data
    image = session.oracle.image
    images, problems = match_data.images(session, merger.literal_bytes)
    if problems:
        raise RuntimeError("src/data/ is not exact: " + problems[0])
    bss_section, _bss = oracle_section_bytes(image, ".bss")
    rdata_section, _rdata = oracle_section_bytes(image, ".rdata")
    data_section, _data = oracle_section_bytes(image, ".data")
    rdata, data = (bytes(a if known else b for a, b, known in zip(images[name].data, images[name].original, images[name].known))
                   for name in (".rdata", ".data"))
    sections = [
        {"name": ".bss", "data": None, "size": bss_section["virtual_size"], "flags": BSS_FLAGS, "relocations": []},
        {"name": ".rdata", "data": rdata, "size": len(rdata), "flags": RDATA_FLAGS, "relocations": []},
        {"name": ".data", "data": data, "size": len(data), "flags": DATA_FLAGS, "relocations": []},
    ]
    ranges = []
    for number, section in enumerate((bss_section, rdata_section, data_section), 1):
        ranges.append((section["va"], section["va"] + section["virtual_size"], number, section["va"]))
    symbols = [
        {"name": ".bss", "value": 0, "section": 1, "type": 0, "storage": 3},
        {"name": ".rdata", "value": 0, "section": 2, "type": 0, "storage": 3},
        {"name": ".data", "value": 0, "section": 3, "type": 0, "storage": 3},
    ]
    defined = set()

    def define(name, va):
        hit = next((entry for entry in ranges if entry[0] <= va < entry[1]), None)
        if hit is None or name in defined:
            return
        defined.add(name)
        symbols.append({"name": name, "value": va - hit[3], "section": hit[2], "type": 0, "storage": 2})

    for name, va in sorted(merger.needed_data_symbols.items(), key=lambda item: item[1]):
        define(name, va)
    for name, va in sorted(merger.literal_addresses.items(), key=lambda item: item[1]):
        define(name, va)
    # A pointer that a source gives is a relocation, so the linker lists it in .reloc as it did for the original.
    section_index = {entry[2]: entry[2] - 1 for entry in ranges}
    functions = {}
    data = bytearray(data)
    for va, target in sorted(images[".data"].pointers.items()):
        hit = next((entry for entry in ranges if entry[0] <= target < entry[1]), None)
        if hit:
            index, addend = section_index[hit[2]], target - hit[3]
        else:
            name = merger.defined_names[target]
            if name not in functions:
                functions[name] = len(symbols)
                symbols.append({"name": name, "value": 0, "section": 0, "type": 0x20, "storage": 2})
            index, addend = functions[name], 0
        struct.pack_into("<I", data, va - data_section["va"], addend)
        sections[2]["relocations"].append((va - data_section["va"], index, REL_DIR32))
    sections[2]["data"] = bytes(data)
    output = data_object_path(out)
    write_coff(output, sections, symbols)
    return {"path": output, "symbols": len(symbols), "public_data_symbols": len(defined),
            "bytes": match_data.summary(session, images[".data"])}


def build_idata_object(session, _merger, out, generated_libraries):
    """Generate .idata import objects from the period import libraries.

    The oracle supplies ordering facts only. Hint/name strings and ordinal values
    come from the import-library members; the 1994 linker resolves every table
    address from relocations in this generated object.
    """
    image = session.oracle.image
    layout = oracle_import_layout(image)
    libraries = period_import_libraries(generated_libraries)
    members = import_member_contents(libraries)
    imp_symbols, _direct_symbols = import_symbol_maps(generated_libraries)

    name_items = []
    for item in layout["name_items"]:
        item = dict(item)
        if item["kind"] == "dll":
            item["bytes"] = members["dlls"].get(item["dll"])
        else:
            item["bytes"] = members["functions"].get((item["dll"], item["name"]))
        if item["bytes"] is None:
            raise RuntimeError("import library for %s has no hint/name bytes for %s" % (item["dll"], item["name"]))
        name_items.append(item)
    first_name_offset = name_items[0]["offset"]
    name_bytes = bytearray()
    name_offsets = {}
    for index, item in enumerate(name_items):
        if item["offset"] - first_name_offset != len(name_bytes):
            raise RuntimeError("import-library hint/name sizes do not reconstruct the oracle layout at %s/%s" %
                               (item["dll"], item["name"]))
        name_offsets[(item["kind"], item["dll"], item["name"])] = len(name_bytes)
        name_bytes.extend(item["bytes"])
    expected_names = layout["raw"][first_name_offset:first_name_offset + len(name_bytes)]
    if bytes(name_bytes) != expected_names:
        wrong = next(index for index, pair in enumerate(zip(name_bytes, expected_names)) if pair[0] != pair[1])
        raise RuntimeError("import-library hint/name bytes differ from the oracle at .idata+0x%x" %
                           (first_name_offset + wrong))

    lookup = bytearray()
    addresses = bytearray()
    lookup_offsets = {}
    address_offsets = {}
    import_offsets = {}
    for dll in layout["memory_order"]:
        lookup_offsets[dll] = len(lookup)
        address_offsets[dll] = len(addresses)
        for entry in layout["entries"][dll]:
            import_offsets[(dll, entry["key"])] = len(addresses)
            if entry["name"] is None:
                value = 0x80000000 | entry["ordinal"]
                lookup.extend(struct.pack("<I", value))
                addresses.extend(struct.pack("<I", value))
            else:
                lookup.extend(b"\0" * 4)
                addresses.extend(b"\0" * 4)
        lookup.extend(b"\0" * 4)
        addresses.extend(b"\0" * 4)

    # Nine descriptors, the terminating null descriptor, and the one additional
    # descriptor-sized run of zeroes present before the first lookup table.
    descriptors = bytearray(20 * (len(layout["descriptor_order"]) + 2))
    sections = [
        {"name": ".idata$2", "data": bytes(descriptors), "size": len(descriptors), "flags": DATA_FLAGS, "relocations": []},
        {"name": ".idata$4", "data": bytes(lookup), "size": len(lookup), "flags": DATA_FLAGS, "relocations": []},
        {"name": ".idata$5", "data": bytes(addresses), "size": len(addresses), "flags": DATA_FLAGS, "relocations": []},
        {"name": ".idata$6", "data": bytes(name_bytes), "size": len(name_bytes), "flags": DATA_FLAGS, "relocations": []},
    ]
    symbols = [
        {"name": ".idata$2", "value": 0, "section": 1, "type": 0, "storage": 3},
        {"name": ".idata$4", "value": 0, "section": 2, "type": 0, "storage": 3},
        {"name": ".idata$5", "value": 0, "section": 3, "type": 0, "storage": 3},
        {"name": ".idata$6", "value": 0, "section": 4, "type": 0, "storage": 3},
    ]

    def add_symbol(name, value, section):
        symbols.append({"name": name, "value": value, "section": section, "type": 0, "storage": 2})
        return len(symbols) - 1

    labels = {}
    for index, dll in enumerate(layout["descriptor_order"]):
        labels[("lookup", dll)] = add_symbol("$ILT%02d" % index, lookup_offsets[dll], 2)
        labels[("addresses", dll)] = add_symbol("$IAT%02d" % index, address_offsets[dll], 3)
        labels[("dll", dll)] = add_symbol("$DLL%02d" % index, name_offsets[("dll", dll, None)], 4)
    for index, item in enumerate(name_items):
        if item["kind"] == "func":
            labels[("name", item["dll"], item["name"])] = add_symbol(
                "$IN%04d" % index, name_offsets[("func", item["dll"], item["name"])], 4)

    defined_imports = set()
    for dll in layout["descriptor_order"]:
        for entry in layout["entries"][dll]:
            import_name = imp_symbols[entry["key"]]
            if import_name in defined_imports:
                continue
            defined_imports.add(import_name)
            add_symbol(import_name, import_offsets[(dll, entry["key"])], 3)
            member_base = import_name[len("__imp__"):].split("@")[0]
            if entry["name"] is None:
                expected = 0x80000000 | entry["ordinal"]
                if members["ordinals"].get((dll, member_base)) != expected:
                    raise RuntimeError("ordinal value for %s!%s is missing or wrong" % (dll, member_base))
            elif (dll, member_base) not in members["functions"]:
                raise RuntimeError("import member for %s!%s is missing" % (dll, member_base))

    for index, dll in enumerate(layout["descriptor_order"]):
        sections[0]["relocations"].extend([
            (index * 20, labels[("lookup", dll)], REL_DIR32NB),
            (index * 20 + 12, labels[("dll", dll)], REL_DIR32NB),
            (index * 20 + 16, labels[("addresses", dll)], REL_DIR32NB),
        ])
    for dll in layout["memory_order"]:
        for entry in layout["entries"][dll]:
            if entry["name"] is None:
                continue
            target = labels[("name", dll, entry["name"])]
            offset = import_offsets[(dll, entry["key"])]
            sections[1]["relocations"].append((offset, target, REL_DIR32NB))
            sections[2]["relocations"].append((offset, target, REL_DIR32NB))

    output = out / "imports.obj"
    write_coff(output, sections, symbols)
    total = sum(len(section["data"]) for section in sections)
    return {"path": output, "symbols": len(symbols), "import_symbols": len(defined_imports), "bytes": total}


def build_tail_object(session, merger, out):
    """Generate the post-game .text tail.

    This is a temporary stage-2 scaffold: bytes after the first import thunk
    are copied from the oracle and export the exact thunk/runtime symbols that
    game objects reference. It isolates game-code comparison from the still
    unresolved CRT/import-library reconstruction problem.
    """
    image = session.oracle.image
    text = next(section for section in image.sections if section["name"] == ".text")
    start = IMPORT_THUNK_START
    end = text["va"] + text["virtual_size"]
    raw = image.data[text["raw_offset"] + start - text["va"]:text["raw_offset"] + end - text["va"]]
    sections = [{"name": ".text", "data": raw, "size": len(raw), "flags": THUNK_TEXT_FLAGS, "relocations": []}]
    symbols = [{"name": ".text", "value": 0, "section": 1, "type": 0, "storage": 3}]
    defined = set()
    for name, va in sorted(merger.tail_symbols.items(), key=lambda item: item[1]):
        if not (start <= va < end) or name in defined:
            continue
        defined.add(name)
        symbols.append({"name": name, "value": va - start, "section": 1, "type": 0x20, "storage": 2})
    entry_va = session.oracle.image.entry_va
    if start <= entry_va < end and "_mainCRTStartup" not in defined:
        symbols.append({"name": "_mainCRTStartup", "value": entry_va - start, "section": 1, "type": 0x20, "storage": 2})
    output = out / "tail.obj"
    write_coff(output, sections, symbols)
    return {"path": output, "symbols": len(symbols), "tail_symbols": len(defined), "bytes": len(raw)}


def write_link_response(game_objects, data_object, idata_object, tail_object, generated_libraries, out):
    executable = out / "gpm2-relink.exe"
    map_file = out / "gpm2-relink.map"
    arguments = [
        "/nologo", "/machine:ix86", "/subsystem:windows", "/incremental:no", "/opt:noref",
        "/force:unresolved", "/force:multiple", "/nodefaultlib", "/entry:mainCRTStartup",
        "/out:" + str(executable), "/map:" + str(map_file),
    ]
    arguments += [str(item["path"]) for item in game_objects]
    arguments += [str(data_object["path"]), str(idata_object["path"]), str(tail_object["path"])]
    arguments += [str(path) for path in period_import_libraries(generated_libraries).values()]
    response = out / "link.rsp"
    response.write_text("\n".join(arguments) + "\n", encoding="ascii")
    return response, executable, map_file


def invoke_linker(response):
    return subprocess.run([str(linker_path()), "@" + str(response)], capture_output=True, text=True,
                          errors="replace", timeout=180)


def compare_text(oracle_path, executable):
    oracle = PEImage(oracle_path)
    rebuilt = PEImage(executable)
    oracle_text = next(section for section in oracle.sections if section["name"] == ".text")
    rebuilt_text = next((section for section in rebuilt.sections if section["name"] == ".text"), None)
    if rebuilt_text is None:
        return {"error": "relinked executable has no .text section"}
    oracle_bytes = oracle.data[oracle_text["raw_offset"]:oracle_text["raw_offset"] + oracle_text["virtual_size"]]
    rebuilt_bytes = rebuilt.data[rebuilt_text["raw_offset"]:rebuilt_text["raw_offset"] + rebuilt_text["virtual_size"]]
    count = min(len(oracle_bytes), len(rebuilt_bytes))
    same = 0
    while same < count and oracle_bytes[same] == rebuilt_bytes[same]:
        same += 1
    first = same if same < count else None
    differences = sum(1 for index in range(count) if oracle_bytes[index] != rebuilt_bytes[index])
    game_end = min(IMPORT_THUNK_START - oracle_text["va"], count)
    game_differences = sum(1 for index in range(game_end) if oracle_bytes[index] != rebuilt_bytes[index])
    oracle_data, rebuilt_data = (oracle_section_bytes(image, ".data")[1] for image in (oracle, rebuilt))
    oracle_idata, rebuilt_idata = (oracle_section_bytes(image, ".idata")[1] for image in (oracle, rebuilt))
    result = {
        "different_data_bytes": sum(a != b for a, b in zip(oracle_data, rebuilt_data)) + abs(len(oracle_data) - len(rebuilt_data)),
        "different_idata_bytes": sum(a != b for a, b in zip(oracle_idata, rebuilt_idata)) + abs(len(oracle_idata) - len(rebuilt_idata)),
        "oracle_text_bytes": len(oracle_bytes), "rebuilt_text_bytes": len(rebuilt_bytes),
        "equal_prefix_bytes": same,
        "first_difference_va": oracle_text["va"] + first if first is not None else None,
        "different_bytes": differences + abs(len(oracle_bytes) - len(rebuilt_bytes)),
        "game_range_end_va": IMPORT_THUNK_START, "game_range_different_bytes": game_differences,
        "sections": [{"name": section["name"], "va": section["va"], "virtual_size": section["virtual_size"],
                      "raw_size": section["raw_size"]} for section in rebuilt.sections],
    }
    if first is not None:
        start = max(0, first - 16)
        stop = min(count, first + 48)
        result.update({"oracle_bytes": oracle_bytes[start:stop].hex(), "rebuilt_bytes": rebuilt_bytes[start:stop].hex(),
                       "context_start_va": oracle_text["va"] + start})
    return result


def merged_game(session, chunk_functions=96, import_libraries=None):
    """(game objects, merger) of every function in oracle order."""
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob("game-*.obj"):
        old.unlink()
    if import_libraries is None:
        import_libraries = build_import_libraries(OUT)
    imp_symbols, direct_symbols = import_symbol_maps(import_libraries)
    selected = exact_source_selection(session)
    compiled = compile_selected(selected)
    return build_game_objects(session, compiled, selected, OUT, imp_symbols, direct_symbols, chunk_functions)


def source_images(session):
    """The initialised sections as the sources give them (match_data.images)."""
    from tools import match_data
    return match_data.images(session, merged_game(session)[1].literal_bytes)


def relink(arguments):
    session = match.Session()
    import_libraries = build_import_libraries(OUT)
    game_objects, merger = merged_game(session, arguments.chunk_functions, import_libraries)
    data_object = build_data_object(session, merger, OUT)
    idata_object = build_idata_object(session, merger, OUT, import_libraries)
    tail_object = build_tail_object(session, merger, OUT)
    response, executable, _map_file = write_link_response(game_objects, data_object, idata_object, tail_object,
                                                         import_libraries, OUT)
    completed = invoke_linker(response)
    log = completed.stdout + completed.stderr
    (OUT / "link.log").write_text(log, encoding="utf-8", errors="replace")
    report = {"link_returncode": completed.returncode, "game_objects": game_objects, "data_object": data_object,
              "idata_object": idata_object, "tail_object": tail_object, "warnings": merger.warnings,
              "executable": str(executable)}
    if executable.is_file() and executable.stat().st_size > 0x1000:
        try:
            report["text_comparison"] = compare_text(match.ORACLE, executable)
        except Exception as error:
            report["text_comparison"] = {"error": str(error)}
    (OUT / "report.json").write_text(json.dumps(report, indent=1, default=str), encoding="utf-8")
    print("game objects: %d (%d functions, %d relocations, %d symbols)" % (
        len(game_objects), sum(item["functions"] for item in game_objects),
        sum(item["relocations"] for item in game_objects), sum(item["symbols"] for item in game_objects)))
    print("data object: %d public data symbols; import object: %d import symbols; tail object: %d symbols" %
          (data_object["public_data_symbols"], idata_object["import_symbols"], tail_object["tail_symbols"]))
    print("starting values in .data: {source} of {total} bytes from source; {artwork} artwork, {runtime} C runtime and "
          "{missing} others from the oracle".format(**data_object["bytes"]))
    print("linker exit: %s (log: %s)" % (completed.returncode, match.shown(OUT / "link.log")))
    if "INTERNAL ERROR" in log:
        print("linker internal error; see link.log")
    if "text_comparison" in report:
        comparison = report["text_comparison"]
        if "error" in comparison:
            print("comparison:", comparison["error"])
        else:
            print(".text equal prefix: %d bytes (first difference 0x%08x)" %
                  (comparison["equal_prefix_bytes"], comparison["first_difference_va"] or 0))
            print(".text differing bytes: %d; before import thunks: %d" %
                  (comparison["different_bytes"], comparison["game_range_different_bytes"]))
            print(".data differing bytes: %d; .idata differing bytes: %d" %
                  (comparison["different_data_bytes"], comparison["different_idata_bytes"]))
    print("report: %s" % match.shown(OUT / "report.json"))
    comparison = report.get("text_comparison", {})
    strict_bad = arguments.strict and (comparison.get("different_bytes") or comparison.get("different_data_bytes") or
                                       comparison.get("different_idata_bytes"))
    return 1 if completed.returncode not in (0, 1) or strict_bad else 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--chunk-functions", type=int, default=96,
                        help="number of oracle functions merged into each synthetic object")
    parser.add_argument("--strict", action="store_true", help="exit nonzero unless all .text bytes match")
    arguments = parser.parse_args(argv)
    return relink(arguments)


if __name__ == "__main__":
    raise SystemExit(main())
