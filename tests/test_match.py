"""Tests for tools/match.py using object files synthesised from oracle bytes.

A synthetic object carries the oracle's own bytes for one function with its
address fields blanked and replaced by relocations, exactly as a compiler
would emit them. Linking it back must reproduce the oracle, so these tests
exercise the matcher without needing any compiler.
"""
import struct
from types import SimpleNamespace

import pytest

from tools import match

VA = 0x00401350
CALL_SITE = 0x0040137B
CALLEE = 0x004AC150


@pytest.fixture(scope="module")
def session():
    return match.Session()


def build_object(code, relocations, function_name):
    """Minimal one-section COFF object. relocations: list of (offset, symbol name, type)."""
    names = [function_name] + sorted({name for _, name, _ in relocations})
    strings = b""
    symbols = b""
    for index, name in enumerate(names):
        encoded = name.encode("ascii")
        if len(encoded) > 8:
            field = struct.pack("<II", 0, 4 + len(strings))
            strings += encoded + b"\0"
        else:
            field = encoded.ljust(8, b"\0")
        symbols += field + struct.pack("<IhHBB", 0, 1 if index == 0 else 0, 0x20 if index == 0 else 0, 2, 0)
    relocation_bytes = b"".join(struct.pack("<IIH", offset, names.index(name), kind) for offset, name, kind in relocations)
    code_offset = 20 + 40
    relocation_offset = code_offset + len(code)
    symbol_offset = relocation_offset + len(relocation_bytes)
    header = struct.pack("<HHIIIHH", 0x14C, 1, 0, symbol_offset, len(names), 0, 0)
    section = b".text\0\0\0" + struct.pack("<IIIIIIHHI", 0, 0, len(code), code_offset, relocation_offset, 0, len(relocations), 0, 0x60000020)
    return header + section + code + relocation_bytes + symbols + struct.pack("<I", 4 + len(strings)) + strings


def object_from_oracle(session, callee_name="_FUN_%08x" % CALLEE, data_prefix="_DAT_"):
    oracle = session.oracle
    code = bytearray(match.oracle_extent(oracle, session.inventory, VA))
    relocations = []
    for site in oracle.relocation_sites():
        if VA <= site < VA + len(code):
            value = struct.unpack_from("<I", code, site - VA)[0]
            struct.pack_into("<I", code, site - VA, 0)
            relocations.append((site - VA, "%s%08x" % (data_prefix, value), match.REL_DIR32))
    struct.pack_into("<I", code, CALL_SITE + 1 - VA, 0)
    relocations.append((CALL_SITE + 1 - VA, callee_name, match.REL_REL32))
    return bytes(code), relocations


def test_symbol_names_carry_virtual_addresses():
    assert match.symbol_va("_FUN_00401350") == 0x00401350
    assert match.symbol_va("_data_dir_commit_00401350@8") == 0x00401350
    assert match.symbol_va("_strcpy") is None
    assert match.symbol_va("_FUN_401350") is None


def test_oracle_bytes_with_relocations_link_back_to_an_exact_match(session):
    code, relocations = object_from_oracle(session)
    assert len(relocations) == 4
    result, = session.evaluate_object(build_object(code, relocations, "_FUN_%08x" % VA))
    assert result["va"] == VA
    assert result["size"] == 98
    assert result["problems"] == []
    assert result["exact"] is True
    assert result["diff"] == []


def test_wrong_instruction_is_reported_with_an_instruction_diff(session):
    code, relocations = object_from_oracle(session)
    changed = bytearray(code)
    assert changed[0x40 : 0x45] == bytes.fromhex("b801000000")
    changed[0x41] = 2
    result, = session.evaluate_object(build_object(bytes(changed), relocations, "_FUN_%08x" % VA))
    assert result["exact"] is False
    assert 0.5 < result["score"] < 1.0
    assert "- 00401390  mov eax, 1" in result["diff"]
    assert "+ 00401390  mov eax, 2" in result["diff"]


def test_reference_to_the_wrong_address_is_a_byte_difference(session):
    code, relocations = object_from_oracle(session, callee_name="_FUN_004ac160")
    result, = session.evaluate_object(build_object(code, relocations, "_FUN_%08x" % VA))
    assert result["exact"] is False
    assert "+ 0040137b  call 0x4ac160" in result["diff"]


def test_unresolved_symbol_blocks_exact_and_names_the_oracle_address(session):
    code, relocations = object_from_oracle(session, callee_name="_mystery")
    result, = session.evaluate_object(build_object(code, relocations, "_FUN_%08x" % VA))
    assert result["exact"] is False
    assert result["score"] == 1.0
    assert result["problems"] == ["unresolved symbol _mystery at +0x2c; the oracle refers to 0x004ac150 here"]
    assert match.label(result) == "BYTES EQUAL, SYMBOLS UNVERIFIED"


def test_symbols_tsv_names_resolve(session, monkeypatch):
    code, relocations = object_from_oracle(session, callee_name="_mystery")
    monkeypatch.setattr(session, "table", {"_mystery": CALLEE})
    result, = session.evaluate_object(build_object(code, relocations, "_FUN_%08x" % VA))
    assert result["exact"] is True


def test_imports_resolve_to_address_table_slots_and_thunks(session):
    oracle = session.oracle
    slot = match.resolve_symbol("__imp__MessageBoxA@16", oracle, {})
    assert slot == oracle.imports["MessageBoxA"]
    assert oracle.section_name(slot) == ".idata"
    thunk = match.resolve_symbol("_strcpy", oracle, {})
    assert oracle.read(thunk, 2) == b"\xff\x25"
    assert struct.unpack("<I", oracle.read(thunk + 2, 4))[0] == oracle.imports["strcpy"]


def test_game_function_inventory_excludes_runtime_library_code(session):
    game = session.game_functions()
    assert len(game) == 2277
    assert all(session.oracle.read(va, 3) == bytes.fromhex("558bec") for va in game)


def test_packet_names_everything_the_function_refers_to(session):
    lines, references = match.annotated_assembly(session, VA)
    assert lines[0].startswith("00401350  55")
    assert references[CALLEE] == "FUN_004ac150"
    assert references[0x006DC714] == "DAT_006dc714 (.bss)"
    starter = match.starter_source(session, VA, references)
    assert starter.startswith("// MATCH: todo\n")
    assert "extern int DAT_006dc714;" in starter
    assert "int FUN_004ac150();" in starter
    assert "int FUN_00401350()" in starter


def test_stamp_rewrites_only_the_first_line(tmp_path):
    path = tmp_path / "fn.c"
    path.write_text("// MATCH: todo\nint x;\n", encoding="utf-8")
    match.stamp(path, "exact")
    assert path.read_text(encoding="utf-8") == "// MATCH: exact\nint x;\n"
    assert match.read_stamp(path) == "exact"


def test_progress_page_line_is_replaced_between_markers(tmp_path, monkeypatch):
    page = tmp_path / "PROGRESS.html"
    page.write_text("<p>a</p><!-- match:begin -->old<!-- match:end --><p>b</p>", encoding="utf-8")
    monkeypatch.setattr(match, "PROGRESS", page)
    match.update_progress_html({"exact_functions": 3, "game_functions": 2277, "exact_bytes": 213, "game_bytes": 1262784, "attempted_functions": 5})
    text = page.read_text(encoding="utf-8")
    assert text.startswith("<p>a</p><!-- match:begin -->") and text.endswith("<!-- match:end --><p>b</p>")
    assert "<strong>3 of 2277 functions</strong> (0.02% of game code bytes); 5 attempted." in text


def test_next_does_not_treat_callee_references_as_sources(session, tmp_path, monkeypatch, capsys):
    source = tmp_path / "caller.c"
    source.write_text(
        "void FUN_00509a90();\n"
        "void caller(void) { FUN_00509a90(); }\n",
        encoding="utf-8",
    )
    monkeypatch.setattr(match, "source_files", lambda: [source])
    arguments = SimpleNamespace(start=0x00509A90, max_bytes=100, smallest=False, count=50)
    assert match.command_next(session, arguments) == 0
    assert "0x00509a90" in capsys.readouterr().out

    source.write_text("int FUN_00509a90()\n{\n    return 0;\n}\n", encoding="utf-8")
    assert match.command_next(session, arguments) == 0
    assert "0x00509a90" not in capsys.readouterr().out


def test_find_source_requires_a_function_definition(tmp_path, monkeypatch):
    reference = tmp_path / "caller.c"
    reference.write_text(
        "void FUN_00509a90();\n"
        "void caller(void) { FUN_00509a90(); }\n",
        encoding="utf-8",
    )
    monkeypatch.setattr(match, "source_files", lambda: [reference])
    monkeypatch.setattr(match, "SRC", tmp_path)
    assert match.find_source(0x00509A90) is None

    definition = tmp_path / "fn_00509a90.c"
    definition.write_text("int FUN_00509a90()\n{\n    return 0;\n}\n", encoding="utf-8")
    monkeypatch.setattr(match, "source_files", lambda: [reference, definition])
    assert match.find_source(0x00509A90) == definition


def test_committed_sources_pass_the_match_gate(session):
    assert match.command_check(session, None) == 0


def test_fast_gate_scope_is_limited_to_match_sources_and_documents():
    from tools import verify

    assert verify.match_scope_only({"src/match/fn_00401350.c", "PROGRESS.html", "docs/MATCHING.md"})
    assert not verify.match_scope_only({"src/match/fn_00401350.c", "tools/match.py"})
    assert not verify.match_scope_only({"src/game/m5_race.c"})
    assert not verify.match_scope_only(None)


def test_automatic_lifter_writes_straight_line_functions(session):
    from tools import match_auto

    source = match_auto.Lifter(session, 0x0040A750).lift()
    assert "__declspec(dllimport) int __stdcall WinHelpA(int, int, int, int);" in source
    assert 'WinHelpA(DAT_006e932c, (int)"gpmhelp.hlp", 3, 0);' in source
    with pytest.raises(match_auto.Unsupported):
        match_auto.Lifter(session, 0x00401350).lift()


def test_pushed_constants_keep_their_sign():
    from tools import match_auto

    assert match_auto.immediate(0xFF, b"\x6a\xff") == "-1"
    assert match_auto.immediate(0x2030, b"\x68\x30\x20\x00\x00") == "0x2030"
    assert match_auto.immediate(8, b"\x6a\x08") == "8"
