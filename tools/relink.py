"""Relink the byte-matched game with the original Visual C++ 2.0 linker and compare every section with the oracle.

The harness merges the one-function objects into larger COFF objects (the 1994 linker cannot pass 2,277 separate
objects) and builds the variables from src/data/. tools/link_inputs.py prepares the libraries. Generated files stay in
build/relink/.
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import extract_resources, link_inputs, match  # noqa: E402
from tools.pe_inventory import PEImage  # noqa: E402

OUT = ROOT / "build" / "relink"
GAME_TEXT_START = 0x00401000
IMPORT_THUNK_START = match.IMPORT_THUNK_START
FINAL_GAME_FUNCTION = 0x00539830
REL_DIR32 = 6
IMAGE_SCN_CNT_CODE = 0x20
TEXT_FLAGS = 0x60500020          # code, execute/read, 16-byte alignment
DATA_FLAGS = 0xC0300040
RDATA_FLAGS = 0x40400040
BSS_FLAGS = 0xC0300080
# The linker writes the debug directory in front of the constants of the game; variables of the C runtime follow each part.
RDATA_START = 0x00714058
RUNTIME_START = {".bss": 0x00713E80, ".rdata": 0x00714100, ".data": 0x0071EB6C}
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
                        pass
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
    """The variables and constants of the game, at the places the oracle has them.

    The values come from src/data/ and from the literals in src/match/, and the artwork from the extracted files.
    """
    from tools import match_data
    image = session.oracle.image
    images, problems = match_data.images(session, merger.literal_bytes)
    if problems:
        raise RuntimeError("src/data/ is not exact: " + problems[0])
    for name, (va, _size) in extract_resources.pictures().items():
        images[".data"].put(va, (extract_resources.OUT / (name + ".bin")).read_bytes())
    ranges = [(start, RUNTIME_START[name], number, start) for number, (name, start) in enumerate(
        ((".bss", image_section(image, ".bss")["va"]), (".rdata", RDATA_START), (".data", image_section(image, ".data")["va"])), 1)]
    content = {}
    for start, end, number, _base in ranges[1:]:
        source = images[(".bss", ".rdata", ".data")[number - 1]]
        for va, missing in source.missing(start, end):
            raise RuntimeError("no source gives the %d bytes at 0x%08x" % (len(missing), va))
        content[number] = bytes(source.data[start - source.va:end - source.va])
    sections = [
        {"name": ".bss", "data": None, "size": ranges[0][1] - ranges[0][0], "flags": BSS_FLAGS, "relocations": []},
        {"name": ".rdata", "data": content[2], "size": len(content[2]), "flags": RDATA_FLAGS, "relocations": []},
        {"name": ".data", "data": content[3], "size": len(content[3]), "flags": DATA_FLAGS, "relocations": []},
    ]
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
    for item in match_data.definitions(session)[0]:
        if item.empty:
            define(item.name, item.va)
    for name, va in sorted(merger.literal_addresses.items(), key=lambda item: item[1]):
        define(name, va)
    # A pointer that a source gives is a relocation, so the linker lists it in .reloc as it did for the original.
    functions = {}
    data, data_start = bytearray(content[3]), ranges[2][0]
    for va, target in sorted(images[".data"].pointers.items()):
        hit = next((entry for entry in ranges if entry[0] <= target < entry[1]), None)
        if hit:
            index, addend = hit[2] - 1, target - hit[3]
        else:
            name = merger.defined_names[target]
            if name not in functions:
                functions[name] = len(symbols)
                symbols.append(link_inputs.undefined(name))
            index, addend = functions[name], 0
        struct.pack_into("<I", data, va - data_start, addend)
        sections[2]["relocations"].append((va - data_start, index, REL_DIR32))
    sections[2]["data"] = bytes(data)
    output = data_object_path(out)
    write_coff(output, sections, symbols)
    return {"path": output, "symbols": len(symbols), "public_data_symbols": len(defined)}


def serial_variable(va):
    return "_DAT_%08x" % va


def build_library_inputs(session, merger, generated, out):
    """[path] of everything that follows the objects on the command line, in the order of the original."""
    oracle, linker = session.oracle, linker_path()
    imp_symbols, direct_symbols = import_symbol_maps(generated)
    ranks = link_inputs.import_ranks(oracle.image)
    folder = out / "libraries"
    folder.mkdir(exist_ok=True)

    def numbered(path, dll, name=None):
        target = folder / (name or Path(path).name.lower())
        link_inputs.numbered_library(path, target, dll, ranks, other_null_descriptor=dll == "DPLAYX.dll")
        return target

    exported = {va: name for name, va in merger.tail_symbols.items()
                if link_inputs.SERIAL_CODE[0] <= va < link_inputs.SERIAL_CODE[1]}
    sections, symbols = link_inputs.serial_object(oracle, exported, imp_symbols, direct_symbols, serial_variable)
    serial = out / "serial.obj"
    write_coff(serial, sections, symbols)
    _kind, _description, compiled = match.compile_sources([link_inputs.DATA / "direct_play.c"], cache="data-obj")
    interface, = compiled.values()
    return [
        numbered(library_path("USER32.LIB"), "USER32.dll"),
        numbered(library_path("WINMM.LIB"), "WINMM.dll"),
        numbered(library_path("KERNEL32.LIB"), "KERNEL32.dll"),
        numbered(library_path("COMDLG32.LIB"), "comdlg32.dll"),
        numbered(generated["wing32"], "WING32.dll"),
        numbered(library_path("SHELL32.LIB"), "SHELL32.dll"),
        numbered(library_path("MSVCRT.LIB"), "MSVCRT20.dll"),
        # The start-up code of the C runtime asks for kernel32.lib itself, so the linker searches it again here.
        numbered(library_path("KERNEL32.LIB"), "KERNEL32.dll", "kernel32-again.lib"),
        numbered(library_path("GDI32.LIB"), "GDI32.dll"),
        numbered(generated["dplayx"], "DPLAYX.dll"),
        link_inputs.make_library([interface], folder / "dxguid.lib", linker),
        link_inputs.make_library([serial], folder / "serial.lib", linker),
    ]


def build_order_object(session, generated, out):
    _imp_symbols, direct_symbols = import_symbol_maps(generated)
    names = link_inputs.symbol_order(session.oracle, direct_symbols)
    output = out / "order.obj"
    write_coff(output, [{"name": ".text", "data": b"", "size": 0, "flags": TEXT_FLAGS, "relocations": []}],
               [link_inputs.undefined(name) for name in names])
    return output


def write_link_response(objects, libraries, resources, out):
    executable = out / "gpm2-relink.exe"
    arguments = [
        "/nologo", "/machine:ix86", "/subsystem:windows", "/incremental:no", "/opt:noref", "/nodefaultlib", "/debug",
        "/def:" + str(link_inputs.MODULE_DEFINITION), "/out:" + str(executable), "/map:" + str(out / "gpm2-relink.map"),
    ]
    arguments += [str(path) for path in objects + libraries + [resources]]
    response = out / "link.rsp"
    response.write_text("\n".join(arguments) + "\n", encoding="ascii")
    return response, executable


def invoke_linker(response):
    # The linker starts CVTRES.EXE for the resource file.
    environment = dict(os.environ, PATH=str(linker_path().parent) + os.pathsep + os.environ.get("PATH", ""))
    return subprocess.run([str(linker_path()), "@" + str(response)], capture_output=True, text=True,
                          errors="replace", timeout=180, env=environment)


def image_section(image, name):
    return next((section for section in image.sections if section["name"] == name), None)


def link_dates(image, name):
    """The offsets in a section that hold the time of the link, or places in the file that depend on debug records."""
    directory = {".rdata": 6, ".edata": 0, ".rsrc": 2}.get(name)
    if directory is None:
        return set()
    entry = image.directory(directory)
    start = entry["rva"] - image_section(image, name)["rva"]
    if name == ".rdata":
        # The linker leaves four bytes of its own memory between the directory and the first constant.
        return set(range(start, RDATA_START - image_section(image, name)["va"]))
    if name == ".edata":
        return set(range(start + 4, start + 8))
    found, pending = set(), [0]
    raw = oracle_section_bytes(image, name)[1]
    while pending:
        at = pending.pop()
        found |= set(range(at + 4, at + 8))
        count = sum(struct.unpack_from("<HH", raw, at + 12))
        targets = [struct.unpack_from("<I", raw, at + 16 + index * 8 + 4)[0] for index in range(count)]
        pending += [target & 0x7FFFFFFF for target in targets if target & 0x80000000]
    return found


def compare_images(oracle_path, executable):
    """{section name: {address, size, different bytes}} for every section of the oracle."""
    oracle, rebuilt = PEImage(oracle_path), PEImage(executable)
    result = {}
    for section in oracle.sections:
        name = section["name"]
        ours = image_section(rebuilt, name)
        if ours is None:
            result[name] = {"va": section["va"], "size": section["virtual_size"], "different": section["virtual_size"], "first": section["va"]}
            continue
        dates = link_dates(oracle, name)
        a, b = (oracle_section_bytes(image, name)[1] if section["raw_size"] else b"" for image in (oracle, rebuilt))
        wrong = [at for at, (x, y) in enumerate(zip(a, b)) if x != y and at not in dates]
        moved = (section["va"], section["virtual_size"]) != (ours["va"], ours["virtual_size"])
        result[name] = {"va": ours["va"], "size": ours["virtual_size"], "different": len(wrong) + abs(len(a) - len(b)) + moved,
                        "first": section["va"] + (wrong[0] if wrong else 0) if wrong or moved else None}
    result["entry"] = {"va": rebuilt.entry_va, "size": 4, "different": int(rebuilt.entry_va != oracle.entry_va), "first": None}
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
    resources = extract_resources.extract(session.oracle.image)
    data_object = build_data_object(session, merger, OUT)
    objects = [build_order_object(session, import_libraries, OUT)]
    objects += [item["path"] for item in game_objects] + [data_object["path"]]
    libraries = build_library_inputs(session, merger, import_libraries, OUT)
    response, executable = write_link_response(objects, libraries, resources, OUT)
    executable.unlink(missing_ok=True)
    completed = invoke_linker(response)
    log = completed.stdout + completed.stderr
    (OUT / "link.log").write_text(log, encoding="utf-8", errors="replace")
    sections = compare_images(match.ORACLE, executable) if executable.is_file() else {}
    report = {"link_returncode": completed.returncode, "game_objects": game_objects, "data_object": data_object,
              "warnings": merger.warnings, "executable": str(executable), "sections": sections}
    (OUT / "report.json").write_text(json.dumps(report, indent=1, default=str), encoding="utf-8")
    print("game objects: %d (%d functions, %d relocations); %d variables and constants" % (
        len(game_objects), sum(item["functions"] for item in game_objects),
        sum(item["relocations"] for item in game_objects), data_object["public_data_symbols"]))
    print("linker exit: %s (log: %s)" % (completed.returncode, match.shown(OUT / "link.log")))
    if not sections:
        print(log[-2000:])
        return 1
    for name, item in sections.items():
        first = "" if item["first"] is None else ", the first at 0x%08x" % item["first"]
        print("%-6s 0x%08x, %7d bytes: %d different%s" % (name, item["va"], item["size"], item["different"], first))
    different = sum(item["different"] for item in sections.values())
    print("the program is the original, apart from the date of the link" if not different else "%d bytes differ" % different)
    return 1 if completed.returncode or (arguments.strict and different) else 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--chunk-functions", type=int, default=96,
                        help="number of oracle functions merged into each synthetic object")
    parser.add_argument("--strict", action="store_true", help="exit nonzero unless every section matches")
    arguments = parser.parse_args(argv)
    return relink(arguments)


if __name__ == "__main__":
    raise SystemExit(main())
