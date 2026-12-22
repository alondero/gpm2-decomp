"""Tests for tools/match.py using object files synthesised from oracle bytes.

A synthetic object carries the oracle's own bytes for one function with its
address fields blanked and replaced by relocations, exactly as a compiler
would emit them. Linking it back must reproduce the oracle, so these tests
exercise the matcher without needing any compiler.
"""
import struct
import tempfile
from pathlib import Path
from types import SimpleNamespace

import pytest

from tools import match

ORACLE = Path(__file__).resolve().parents[1] / "GPM2" / "GPM2.EXE"
VA = 0x00401350
CALL_SITE = 0x0040137B
CALLEE = 0x004AC150


@pytest.fixture(scope="module")
def session():
    if not ORACLE.is_file():
        pytest.skip("oracle executable not present")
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


def test_control_flow_targets_are_normalised_for_structural_scores():
    assert match.structural_instruction_text((0, b"", "call 0x004ac150")) == "call <target>"
    assert match.structural_instruction_text((0, b"", "jne 0x00401390")) == "jne <target>"
    assert match.structural_instruction_text((0, b"", "cmp eax, 0x10")) == "cmp eax, 0x10"
    assert match.structural_instruction_text((0, b"", "call dword ptr [0x00720614]")) == "call dword ptr [0x00720614]"


PROLOGUE, EPILOGUE = bytes.fromhex("558bec"), bytes.fromhex("c9c3")
STORE_SLOT_10, STORE_SLOT_14 = bytes.fromhex("8945f0"), bytes.fromhex("8945ec")
LOAD_ONE, LOAD_TWO = bytes.fromhex("b801000000"), bytes.fromhex("b802000000")


def test_masked_text_hides_local_slots_and_control_flow_targets_but_keeps_parameters():
    assert match.masked_instruction_text((0, b"", "mov dword ptr [ebp - 0x10], eax")) == "mov dword ptr [ebp - <slot>], eax"
    assert match.masked_instruction_text((0, b"", "lea eax, [ebp + eax*4 - 0x1c]")) == "lea eax, [ebp + eax*4 - <slot>]"
    assert match.masked_instruction_text((0, b"", "mov dword ptr [ebp - 8], eax")) == "mov dword ptr [ebp - <slot>], eax"
    assert match.masked_instruction_text((0, b"", "mov eax, dword ptr [ebp + 8]")) == "mov eax, dword ptr [ebp + 8]"
    assert match.masked_instruction_text((0, b"", "jne 0x00401390")) == "jne <target>"
    assert match.masked_instruction_text((0, b"", "sub esp, 0x10")) == "sub esp, 0x10"


def test_masked_score_ignores_a_shifted_stack_slot():
    oracle = PROLOGUE + STORE_SLOT_10 + LOAD_ONE + EPILOGUE
    ours = PROLOGUE + STORE_SLOT_14 + LOAD_ONE + EPILOGUE
    score, differing = match.masked_score(ours, oracle, VA)
    assert differing == 0
    assert score == 0.999
    assert match.masked_score(oracle, oracle, VA) == (1.0, 0)


def test_masked_score_counts_real_instruction_differences():
    oracle = PROLOGUE + STORE_SLOT_10 + LOAD_ONE + EPILOGUE
    ours = PROLOGUE + STORE_SLOT_14 + LOAD_TWO + EPILOGUE
    score, differing = match.masked_score(ours, oracle, VA)
    assert differing == 1
    assert 0.5 < score < 0.999


def test_masked_score_counts_extra_instructions_on_our_side():
    oracle = PROLOGUE + STORE_SLOT_10 + EPILOGUE
    ours = PROLOGUE + STORE_SLOT_10 + bytes.fromhex("25ffff0000") + EPILOGUE   # and eax, 0xffff
    assert match.masked_score(ours, oracle, VA)[1] == 1


def test_masked_diff_shows_only_real_differences():
    oracle = PROLOGUE + STORE_SLOT_10 + LOAD_ONE + EPILOGUE
    ours = PROLOGUE + STORE_SLOT_14 + LOAD_TWO + EPILOGUE
    _, diff = match.compare(ours, oracle, VA, masked=True)
    changed = [line for line in diff if line[:1] in "-+"]
    assert changed == ["- 00401356  mov eax, 1", "+ 00401356  mov eax, 2"]


def test_evaluated_functions_carry_masked_scores(session):
    code, relocations = object_from_oracle(session)
    changed = bytearray(code)
    changed[0x41] = 2
    result, = session.evaluate_object(build_object(bytes(changed), relocations, "_FUN_%08x" % VA))
    assert result["masked_differences"] == 1
    assert result["score"] <= result["masked_score"] < 1.0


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


def hardcode_first_data_relocation(session):
    """Oracle object whose first absolute relocation is replaced by its literal address, as `_asm push 0x...` emits."""
    code, relocations = object_from_oracle(session)
    code = bytearray(code)
    offset, name, kind = next(item for item in relocations if item[2] == match.REL_DIR32)
    struct.pack_into("<I", code, offset, int(name[-8:], 16))
    return bytes(code), [item for item in relocations if item[0] != offset], offset


def test_hardcoded_address_without_relocation_blocks_exact(session):
    code, relocations, offset = hardcode_first_data_relocation(session)
    result, = session.evaluate_object(build_object(code, relocations, "_FUN_%08x" % VA))
    assert result["score"] == 1.0
    assert result["exact"] is False
    assert result["problems"] == ["no relocation at +0x%x where the oracle relocates an address" % offset]


def test_relocation_where_the_oracle_has_none_blocks_exact(session):
    code, relocations = object_from_oracle(session)
    code = bytearray(code)
    assert code[0x40:0x45] == bytes.fromhex("b801000000")
    struct.pack_into("<I", code, 0x41, 0)
    relocations = relocations + [(0x41, "_DAT_00000001", match.REL_DIR32)]
    result, = session.evaluate_object(build_object(bytes(code), relocations, "_FUN_%08x" % VA))
    assert result["score"] == 1.0
    assert result["exact"] is False
    assert result["problems"] == ["relocation at +0x41 where the oracle has a constant"]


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


def test_packet_shows_ledger_types_for_globals(session, tmp_path, monkeypatch):
    from tools import match_types
    ledger = tmp_path / "types.tsv"
    ledger.write_text("name\ttype\tstatus\tfiles\tother types\tfiles needing another type\n"
                      "main_value_006dc714\tint\tproven\t12\tunsigned int x3\t\n", encoding="utf-8")
    monkeypatch.setattr(match_types, "LEDGER", ledger)
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    path, _ = match.write_packet(session, VA)
    assert "- `DAT_006dc714 (.bss)` — ledger: `extern int main_value_006dc714;` (proven, 12 files)" in path.read_text(encoding="utf-8")


def test_stamp_rewrites_only_the_first_line(tmp_path):
    path = tmp_path / "fn.c"
    path.write_text("// MATCH: todo\nint x;\n", encoding="utf-8")
    match.stamp(path, "exact")
    assert path.read_text(encoding="utf-8") == "// MATCH: exact\nint x;\n"
    assert match.read_stamp(path) == "exact"


def test_partial_stamp_records_masked_progress(tmp_path):
    path = tmp_path / "fn.c"
    path.write_text("// MATCH: todo\nint x;\n", encoding="utf-8")
    match.stamp_progress(path, [{"exact": False, "masked_score": 0.9789, "masked_differences": 62}])
    assert path.read_text(encoding="utf-8") == "// MATCH: partial (masked 97.9%, 62 differ)\nint x;\n"
    assert match.read_stamp(path) == "partial"
    assert match.stamped_differences(path) == 62
    match.stamp_progress(path, [{"exact": True, "masked_score": 1.0, "masked_differences": 0}])
    assert path.read_text(encoding="utf-8") == "// MATCH: exact\nint x;\n"


def test_next_resume_lists_partial_sources_closest_first(session, tmp_path, monkeypatch, capsys):
    sources = []
    for va, stamp_line in ((0x00401350, "partial (masked 90.0%, 40 differ)"), (0x004013C0, "partial (masked 99.0%, 3 differ)"),
                           (0x00509A90, "exact")):
        path = tmp_path / ("fn_%08x.c" % va)
        path.write_text("// MATCH: %s\nint FUN_%08x(void)\n{\n    return 0;\n}\n" % (stamp_line, va), encoding="utf-8")
        sources.append(path)
    monkeypatch.setattr(match, "source_files", lambda: sources)
    arguments = SimpleNamespace(start=0, max_bytes=1 << 30, smallest=False, closest=False, resume=True, shard=None, count=5)
    assert match.command_next(session, arguments) == 0
    lines = [line for line in capsys.readouterr().out.splitlines() if line.startswith("  0x")]
    assert [line.split()[0] for line in lines] == ["0x004013c0", "0x00401350"]
    assert "3 differ" in lines[0]


def test_next_shard_splits_the_queue_round_robin(session, tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(match, "STARTERS", tmp_path / "starters")
    monkeypatch.setattr(match, "source_files", lambda: [])
    write_starter_index(match.STARTERS, {0x00509A90: 0.81, 0x00401350: 0.99, 0x004013C0: 0.42})
    seen = []
    for shard in ("1/2", "2/2"):
        arguments = SimpleNamespace(start=0, max_bytes=1 << 30, smallest=False, closest=True, resume=False, shard=shard, count=5)
        assert match.command_next(session, arguments) == 0
        seen.append([line.split()[0] for line in capsys.readouterr().out.splitlines() if line.startswith("  0x")])
    assert seen == [["0x00401350", "0x004013c0"], ["0x00509a90"]]


def test_progress_page_line_is_replaced_between_markers(tmp_path, monkeypatch):
    page = tmp_path / "PROGRESS.html"
    page.write_text("<p>a</p><!-- match:begin -->old<!-- match:end --><p>b</p>", encoding="utf-8")
    monkeypatch.setattr(match, "PROGRESS", page)
    match.update_progress_html({"exact_functions": 3, "game_functions": 2277, "exact_bytes": 213, "game_bytes": 1262784,
                                "attempted_functions": 5, "c_functions": 2, "c_bytes": 126})
    text = page.read_text(encoding="utf-8")
    assert text.startswith("<p>a</p><!-- match:begin -->") and text.endswith("<!-- match:end --><p>b</p>")
    assert "Decompiled to C: <strong>2 of 2277 functions</strong> (0.01% of game code bytes)." in text
    assert "Rebuildable (C plus assembly scaffolds): 3 functions (0.02% of game code bytes); 5 attempted." in text


def test_inline_assembly_marks_a_source_as_scaffold(tmp_path):
    plain = tmp_path / "fn_00401000.c"
    plain.write_text("// MATCH: exact\n// mentions _asm in a comment only\nint FUN_00401000(void)\n{\n    return 0;\n}\n", encoding="utf-8")
    mixed = tmp_path / "fn_00401010.c"
    mixed.write_text("// MATCH: exact\nint FUN_00401010(void)\n{\n    x = 1;\n    _asm inc eax\n}\n", encoding="utf-8")
    emitted = tmp_path / "fn_00401020.c"
    emitted.write_text("// MATCH: exact\nint FUN_00401020(void)\n{\n    __asm { nop }\n}\n", encoding="utf-8")
    assert match.uses_inline_assembly(plain) is False
    assert match.uses_inline_assembly(mixed) is True
    assert match.uses_inline_assembly(emitted) is True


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


def test_concurrent_compiles_use_private_staging_directories(tmp_path, monkeypatch):
    """Parallel agents share build/match/obj; each compile must stage its response file and objects privately."""
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    monkeypatch.setattr(match, "SRC", tmp_path)
    seen = []

    def runner(sources, output):
        seen.append(Path(output))
        (Path(output) / "compile.rsp").write_text("\n".join(sources), encoding="ascii")
        for source in sources:
            (Path(output) / (Path(source).stem + ".obj")).write_bytes(Path(source).read_bytes())
        return SimpleNamespace(stdout="", stderr="")

    monkeypatch.setattr(match, "find_compiler", lambda config: ("original", "fake", runner))
    first, second = tmp_path / "fn_a.c", tmp_path / "fn_b.c"
    first.write_text("int a;", encoding="utf-8")
    second.write_text("int b;", encoding="utf-8")
    objects = tmp_path / "out" / "obj"
    _, _, one = match.compile_sources([first], config={})
    _, _, two = match.compile_sources([second], config={})
    assert len(seen) == 2 and seen[0] != seen[1]
    assert all(path != objects and path.parent == objects for path in seen)
    assert one[first] == objects / "fn_a.obj" and one[first].read_bytes() == b"int a;"
    assert two[second] == objects / "fn_b.obj" and two[second].read_bytes() == b"int b;"
    assert not any(path.exists() for path in seen)


def test_compile_errors_are_attributed_to_their_own_file_when_banners_are_full_paths():
    log = (
        "F:\\work\\fn_a.c\n"
        "F:\\work\\fn_a.c(3) : error C2373: 'first' : redefinition\n"
        "F:\\work\\fn_b.c\n"
        "F:\\work\\fn_b.c(9) : error C2065: 'second' : undeclared identifier\n"
    )
    assert match.compile_errors(log, "fn_b.c") == "F:\\work\\fn_b.c(9) : error C2065: 'second' : undeclared identifier"
    assert match.compile_errors(log, "fn_a.c") == "F:\\work\\fn_a.c(3) : error C2373: 'first' : redefinition"


def write_starter_index(directory, scores, masked=None):
    directory.mkdir(parents=True, exist_ok=True)
    index = {}
    for va, score in scores.items():
        (directory / ("fn_%08x.c" % va)).write_text("// MATCH: todo\nint FUN_%08x(void)\n{\n    return %d;\n}\n" % (va, va & 0xff), encoding="utf-8")
        index["%08x" % va] = {"score": score, "exact": False, "error": None}
        if masked and va in masked:
            index["%08x" % va].update(masked=masked[va][0], masked_differences=masked[va][1])
    (directory / "index.json").write_text(__import__("json").dumps(index), encoding="utf-8")


def test_new_starts_from_the_scored_ghidra_starter(session, tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(match, "SRC", tmp_path / "src")
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    monkeypatch.setattr(match, "STARTERS", tmp_path / "out" / "starters")
    monkeypatch.setattr(match, "source_files", lambda: sorted((tmp_path / "src").glob("*.c")))
    write_starter_index(match.STARTERS, {VA: 0.9732})
    match.command_new(session, SimpleNamespace(va=["0x%x" % VA]))
    created = (tmp_path / "src" / ("fn_%08x.c" % VA)).read_text(encoding="utf-8")
    assert "return %d;" % (VA & 0xff) in created
    assert "97.3%" in capsys.readouterr().out


def test_next_closest_lists_the_best_starters_first(session, tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(match, "STARTERS", tmp_path / "starters")
    monkeypatch.setattr(match, "source_files", lambda: [])
    write_starter_index(match.STARTERS, {0x00509A90: 0.81, 0x00401350: 0.99, 0x004013C0: 0.42})
    arguments = SimpleNamespace(start=0, max_bytes=1 << 30, smallest=False, closest=True, count=2)
    assert match.command_next(session, arguments) == 0
    lines = [line for line in capsys.readouterr().out.splitlines() if line.startswith("  0x")]
    assert [line.split()[0] for line in lines] == ["0x00401350", "0x00509a90"]
    assert "99.0%" in lines[0]


def test_next_closest_prefers_the_masked_score_when_recorded(session, tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(match, "STARTERS", tmp_path / "starters")
    monkeypatch.setattr(match, "source_files", lambda: [])
    write_starter_index(match.STARTERS, {0x00509A90: 0.55, 0x00401350: 0.99, 0x004013C0: 0.42},
                        masked={0x00509A90: (0.98, 4), 0x00401350: (0.90, 9)})
    arguments = SimpleNamespace(start=0, max_bytes=1 << 30, smallest=False, closest=True, count=3)
    assert match.command_next(session, arguments) == 0
    lines = [line for line in capsys.readouterr().out.splitlines() if line.startswith("  0x")]
    assert [line.split()[0] for line in lines] == ["0x00509a90", "0x00401350", "0x004013c0"]
    assert "masked  98.0%" in lines[0] and "4 instructions differ" in lines[0]


def test_rescore_records_masked_scores_in_the_starter_index(session, tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(match, "STARTERS", tmp_path / "starters")
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    already_matched = tmp_path / "src" / "fn_004013c0.c"
    already_matched.parent.mkdir()
    already_matched.write_text("int FUN_004013c0(void)\n{\n    return 0;\n}\n", encoding="utf-8")
    monkeypatch.setattr(match, "source_files", lambda: [already_matched])
    write_starter_index(match.STARTERS, {0x00509A90: 0.55, 0x00401350: 0.99, 0x004013C0: 0.42})
    compiled = []

    def fake_evaluate(paths):
        report = {}
        for path in paths:
            compiled.append(Path(path).stem)
            va = int(Path(path).stem[-8:], 16)
            report[path] = {"error": None, "functions": [
                {"va": va, "score": 0.5, "masked_score": 0.875 if va == 0x00509A90 else 0.75, "masked_differences": 3}]}
        return "original", "test compiler", report

    monkeypatch.setattr(session, "evaluate_sources", fake_evaluate)
    assert match.command_rescore(session, SimpleNamespace()) == 0
    index = __import__("json").loads((match.STARTERS / "index.json").read_text(encoding="utf-8"))
    assert index["00509a90"]["masked"] == 0.875
    assert index["00509a90"]["masked_differences"] == 3
    assert index["00401350"]["masked"] == 0.75
    assert index["00401350"]["score"] == 0.99
    assert "masked" not in index["004013c0"]
    assert sorted(compiled) == ["starter_00401350", "starter_00509a90"]


def test_ghidra_starter_rules():
    from tools import match_ghidra

    assert match_ghidra.strip_final_return("void f(void)\n{\n  g();\n  return;\n}\n") == "void f(void)\n{\n  g();\n}\n"
    assert match_ghidra.call_arity("x = SendMessageA(h,0xc4,0,(LPARAM)buf);", "SendMessageA") == 4
    assert match_ghidra.call_arity("GetTickCount();", "GetTickCount") == 0
    sizes = {0x006E5738: {("dword", False)}, 0x006DC714: {("dword", False)}}
    assert match_ghidra.global_type("DAT_006e5738", sizes, False, "*(undefined4 *)(&DAT_006e5738 + i * 0x40) = 1;") == "unsigned char DAT_006e5738"
    assert match_ghidra.global_type("DAT_006dc714", sizes, True, "DAT_006dc714 = 1;") == "int DAT_006dc714"
    assert match_ghidra.global_type("s_Benetton_006f0010", sizes, False) == "char s_Benetton_006f0010[]"
    assert match_ghidra.clean_head("void __thiscall FUN_00401000(int param_1)") == "int __fastcall FUN_00401000(int param_1)"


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


def test_scaffolds_count_as_rebuildable_but_not_as_c(session, tmp_path, monkeypatch):
    c_dir, scaffold_dir = tmp_path / "match", tmp_path / "scaffold"
    c_dir.mkdir()
    scaffold_dir.mkdir()
    c_exact = c_dir / "fn_00401350.c"
    c_exact.write_text("// MATCH: exact\nint FUN_00401350(void)\n{\n    return 0;\n}\n", encoding="utf-8")
    c_partial = c_dir / "fn_004013c0.c"
    c_partial.write_text("// MATCH: partial\nint FUN_004013c0(void)\n{\n    return 0;\n}\n", encoding="utf-8")
    redundant = scaffold_dir / "asm_00401350.c"
    covering = scaffold_dir / "asm_004013c0.c"
    for path in (redundant, covering):
        path.write_text("// MATCH: exact\nint FUN_%s(void)\n{\n    _asm nop\n}\n" % path.stem[4:], encoding="utf-8")
    monkeypatch.setattr(match, "source_files", lambda: [c_exact, c_partial])
    monkeypatch.setattr(match, "scaffold_files", lambda: [redundant, covering])
    exact = {c_exact, redundant, covering}

    def evaluate(paths, **_):
        report = {}
        for path in paths:
            va = int(path.stem[-8:], 16)
            report[path] = {"error": None, "functions": [{"name": "FUN_%08x" % va, "va": va, "size": 0, "score": 1.0,
                                                          "exact": path in exact, "problems": []}]}
        return "original", "test", report

    monkeypatch.setattr(session, "evaluate_sources", evaluate)
    summary, _ = match.summarise(session)
    sizes = {va: len(match.oracle_extent(session.oracle, session.inventory, va)) for va in (0x00401350, 0x004013C0)}
    assert summary["c_functions"] == 1 and summary["c_bytes"] == sizes[0x00401350]
    assert summary["exact_functions"] == 2 and summary["exact_bytes"] == sum(sizes.values())
    assert summary["redundant_scaffolds"] == ["asm_00401350.c"]


def switch_scaffold(session, tmp_path):
    """Scaffold for a small switch function, generated from the oracle (scaffolds are never committed)."""
    from tools import match_masm

    text, _ = match_masm.render(session, match_masm.discover(session, 0x004653A0))
    path = tmp_path / "asm_004653a0.asm"
    path.write_text(text.replace("; MATCH: todo", "; MATCH: exact", 1), encoding="utf-8")
    return path


def test_assembly_scaffold_defines_its_proc_and_carries_a_stamp(session, tmp_path):
    path = switch_scaffold(session, tmp_path)
    assert match.defined_function_vas([path]) == {0x004653A0}
    assert match.read_stamp(path) == "exact"
    match.stamp(path, "partial")
    assert path.read_text(encoding="utf-8").startswith("; MATCH: partial\n; Oracle function at virtual address 0x004653a0.")
    assert match.is_scaffold(path) is True


def test_assembly_scaffold_with_a_jump_table_assembles_to_an_exact_match(session, tmp_path, monkeypatch):
    if match.find_assembler(match.load_config()) is None:
        pytest.skip("no assembler installed")
    monkeypatch.setattr(match, "OUT", tmp_path)
    path = switch_scaffold(session, tmp_path)
    _, _, report = session.evaluate_sources([path])
    assert report[path]["error"] is None
    result, = report[path]["functions"]
    assert result["va"] == 0x004653A0 and result["problems"] == [] and result["exact"] is True


def test_assembly_errors_are_reported_per_file(session, tmp_path, monkeypatch):
    if match.find_assembler(match.load_config()) is None:
        pytest.skip("no assembler installed")
    monkeypatch.setattr(match, "OUT", tmp_path)
    path = tmp_path / "asm_00401000.asm"
    path.write_text(".386\n.model flat\n_TEXT SEGMENT\nbogus eax\n_TEXT ENDS\nEND\n", encoding="utf-8")
    _, _, report = session.evaluate_sources([path])
    assert "bogus" in report[path]["error"] or "error" in report[path]["error"]


def test_import_jumps_are_not_part_of_the_last_game_function(session):
    """The linker placed the import jumps right after the last function; no source line makes them."""
    code = match.oracle_extent(session.oracle, session.inventory, 0x00539830)
    assert code == bytes.fromhex("558bec535657a0eab25700e9000000005f5e5bc9c3")


# --------------------------------------------------------------------------
# Readable names and shared headers
# --------------------------------------------------------------------------

STOP_ALL_MUSIC = """
extern int DAT_0061b250;
extern int restart_sound;
extern char sound_after_speech[];
int stop_music_device();
int pause_for_sound();
int strcpy();

void stop_all_music()
{
    restart_sound = 0;
    DAT_0061b250 = 0;
    strcpy(%s, "none");
    stop_music_device();
    pause_for_sound("terminate_music");
}
"""


def test_a_literal_cannot_stand_for_a_variable_that_holds_the_same_text(session):
    """sound_after_speech starts as "none", so the bytes agree, but other functions read what is copied there."""
    if match.find_compiler(match.load_config())[0] != "original":
        pytest.skip("needs the original compiler")
    match.OUT.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=match.OUT) as folder:  # the compiler needs the project's own drive
        right, wrong = Path(folder) / "literal_right.c", Path(folder) / "literal_wrong.c"
        right.write_text(STOP_ALL_MUSIC % "sound_after_speech", encoding="utf-8")
        wrong.write_text(STOP_ALL_MUSIC % '"none"', encoding="utf-8")
        _, _, report = session.evaluate_sources([right, wrong], cache="obj-test")
    assert report[right]["functions"][0]["exact"], report[right]
    result, = report[wrong]["functions"]
    assert not result["exact"] and "0x007191f8" in result["problems"][0]


def use_ledger(tmp_path, monkeypatch, text):
    (tmp_path / "names.tsv").write_text(text, encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)


def test_ledger_names_resolve_like_address_suffixes(tmp_path, monkeypatch):
    use_ledger(tmp_path, monkeypatch, "# comment\nname\taddress\tevidence\nteams\t0x0069eb30\tsave block\nrun_race\t0x00401350\tx\n")
    assert match.symbol_va("_teams") == 0x0069EB30
    assert match.symbol_va("_run_race@8") == match.symbol_va("@run_race@8") == match.symbol_va("run_race") == 0x00401350
    assert match.symbol_va("_FUN_004ac150") == 0x004AC150
    assert match.symbol_va("_teams_unknown") is None


def test_ledger_rejects_a_name_or_address_used_twice(tmp_path, monkeypatch):
    use_ledger(tmp_path, monkeypatch, "teams\t0x0069eb30\ta\nteams\t0x0069eb31\tb\n")
    with pytest.raises(ValueError, match="teams"):
        match.symbol_va("_teams")
    other = tmp_path / "other"
    other.mkdir()
    use_ledger(other, monkeypatch, "teams\t0x0069eb30\ta\nsquads\t0x0069eb30\tb\n")
    with pytest.raises(ValueError, match="0x0069eb30"):
        match.symbol_va("_teams")


def test_object_with_ledger_names_is_exact(session, tmp_path, monkeypatch):
    use_ledger(tmp_path, monkeypatch, "startup_step\t0x%08x\tx\nhelper\t0x%08x\tx\n" % (VA, CALLEE))
    code, relocations = object_from_oracle(session, callee_name="_helper")
    result, = session.evaluate_object(build_object(bytes(code), relocations, "_startup_step"))
    assert result["va"] == VA and result["exact"], result["problems"]


def test_functions_defined_under_ledger_names_are_found(tmp_path, monkeypatch):
    use_ledger(tmp_path, monkeypatch, "startup_step\t0x%08x\tx\nhelper\t0x%08x\tx\n" % (VA, CALLEE))
    path = tmp_path / "fn_00401350.c"
    path.write_text("extern int helper(int a);\nint __stdcall startup_step(int a)\n{\n    return helper(a);\n}\n", encoding="utf-8")
    assert match.defined_function_vas([path]) == {VA}


def test_only_sources_that_include_a_header_are_recompiled_when_it_changes(tmp_path, monkeypatch):
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    monkeypatch.setattr(match, "SRC", tmp_path)
    built = []

    def runner(sources, output):
        for source in sources:
            built.append(Path(source).name)
            (Path(output) / (Path(source).stem + ".obj")).write_bytes(b"x")
        return SimpleNamespace(stdout="", stderr="")

    monkeypatch.setattr(match, "find_compiler", lambda config: ("original", "fake", runner))
    (tmp_path / "types.h").write_text("typedef int T;", encoding="utf-8")
    (tmp_path / "team.h").write_text('#include "types.h"\n', encoding="utf-8")
    user, other = tmp_path / "fn_a.c", tmp_path / "fn_b.c"
    user.write_text('#include "team.h"\nT a;', encoding="utf-8")
    other.write_text("int b;", encoding="utf-8")
    match.compile_sources([user, other], config={})
    built.clear()
    (tmp_path / "types.h").write_text("typedef long T;", encoding="utf-8")
    match.compile_sources([user, other], config={})
    assert built == ["fn_a.c"]
