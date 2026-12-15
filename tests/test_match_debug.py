"""Tests for tools/match_debug.py: frame layout, line attribution and probes."""
from pathlib import Path

import pytest

from tools import match, match_debug

ORACLE = Path(__file__).resolve().parents[1] / "GPM2" / "GPM2.EXE"
VA = 0x00401350
PROLOGUE, EPILOGUE = bytes.fromhex("558bec83ec08"), bytes.fromhex("c9c3")


def original_compiler():
    return match.find_compiler(match.load_config())[0] == "original"


needs_compiler = pytest.mark.skipif(not original_compiler(), reason="original compiler not installed")
needs_oracle = pytest.mark.skipif(not ORACLE.is_file() or not original_compiler(), reason="oracle or compiler missing")


@pytest.fixture(scope="module")
def session():
    return match.Session()


@pytest.fixture
def build_tmp():
    """A scratch folder on the repository's drive: the compiler gets paths relative to src/match."""
    import shutil
    import tempfile
    root = match.ROOT / "build" / "test-tmp"
    root.mkdir(parents=True, exist_ok=True)
    path = Path(tempfile.mkdtemp(dir=root))
    yield path
    shutil.rmtree(path, ignore_errors=True)


def test_wanted_offsets_vote_each_local_into_the_oracle_slot():
    target = PROLOGUE + bytes.fromhex("8945f8") + bytes.fromhex("894dfc") + EPILOGUE   # [ebp-8]=eax, [ebp-4]=ecx
    ours = PROLOGUE + bytes.fromhex("8945fc") + bytes.fromhex("894df8") + EPILOGUE     # [ebp-4]=eax, [ebp-8]=ecx
    layout = match_debug.wanted_offsets(ours, target, VA, {"a": -4, "b": -8, "param_1": 8})
    assert layout == {"a": (-4, -8, 1), "b": (-8, -4, 1)}
    assert match_debug.misplaced(layout) == 2


def test_wanted_offsets_map_array_elements_to_the_array_base():
    target = PROLOGUE + bytes.fromhex("8a45f1") + EPILOGUE    # mov al, [ebp-0xf]: element 1 of an array at ebp-0x10
    ours = PROLOGUE + bytes.fromhex("8a45f5") + EPILOGUE      # mov al, [ebp-0xb]: element 1 of an array at ebp-0xc
    layout = match_debug.wanted_offsets(ours, target, VA, {"buf": -12, "i": -4})
    assert layout["buf"] == (-12, -16, 1)
    assert layout["i"] == (-4, None, 0)


def test_rename_swaps_names_simultaneously_and_only_whole_words():
    source = "int a; int b; int ab; a = b + ab;"
    assert match_debug.rename(source, {"a": "b", "b": "a"}) == "int b; int a; int ab; b = a + ab;"


def test_attribute_lines_marks_only_the_line_with_a_real_difference():
    target = PROLOGUE + bytes.fromhex("b801000000") + bytes.fromhex("8945fc") + EPILOGUE
    ours = PROLOGUE + bytes.fromhex("b802000000") + bytes.fromhex("8945f8") + EPILOGUE
    rows = [(6, 10), (11, 11), (14, 12)]             # mov eax,imm on line 10, the store on 11, epilogue on 12
    lines, differing = match_debug.attribute_lines(ours, target, VA, rows)
    assert differing == 1
    assert lines[10]["bad"] == 1 and lines[10]["diff"] == ["- 00401356  mov eax, 1", "+ 00401356  mov eax, 2"]
    assert lines[11] == {"ok": 1, "bad": 0, "diff": []}


@needs_compiler
def test_debug_records_give_local_offsets_and_source_lines(build_tmp, monkeypatch):
    tmp_path = build_tmp
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    source = tmp_path / "fn_00401350.c"
    source.write_text("int FUN_00401350(int p)\n{\n    int aa;\n    char buf[16];\n    aa = p;\n    buf[1] = 2;\n    return aa;\n}\n", encoding="utf-8")
    data, error = match_debug.compile_one(source, ["/Zi"], "obj-zi")
    assert error is None
    records = match_debug.frame_records(data, "_FUN_00401350")
    assert records["p"] == 8 and records["aa"] < 0 and records["buf"] < 0
    data, error = match_debug.compile_one(source, ["/Zd"], "obj-zd")
    lines = [line for _, line in match_debug.line_table(data, "_FUN_00401350")]
    assert lines[:3] == [5, 6, 7]


@needs_compiler
def test_probe_prints_frame_and_disassembly(build_tmp, monkeypatch):
    tmp_path = build_tmp
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    source = tmp_path / "probe.c"
    source.write_text("int f(int x)\n{\n    int kk;\n    kk = x * 432;\n    return kk;\n}\n", encoding="utf-8")
    out = match_debug.probe(source)
    assert out[0].startswith("f  (")
    assert "kk -4" in out[1] and "x +8" in out[1]
    assert any("lea eax" in line for line in out)


STARTER_004FCD10 = """#include <windows.h>
extern HPALETTE DAT_00713cf4;
extern unsigned char DAT_0058a610;
extern unsigned char DAT_0058a611;
extern unsigned char DAT_0058a612;
extern unsigned char DAT_0058a613;

void FUN_004fcd10(void)

{
  int local_408;
  PALETTEENTRY local_404 [256];

  GetPaletteEntries(DAT_00713cf4,0,0x100,local_404);
  for (local_408 = 0; local_408 < 0x100; local_408 = local_408 + 1) {
    (&DAT_0058a612)[local_408 * 4] = local_404[local_408].peRed;
    (&DAT_0058a611)[local_408 * 4] = local_404[local_408].peGreen;
    (&DAT_0058a610)[local_408 * 4] = local_404[local_408].peBlue;
    (&DAT_0058a613)[local_408 * 4] = 0;
  }
}
"""


@needs_oracle
def test_frame_solver_renames_locals_until_exact(session, build_tmp, monkeypatch):
    tmp_path = build_tmp
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    report, error = match_debug.frame_report(session, _write(tmp_path, STARTER_004FCD10), 0x004FCD10)
    assert error is None and report["masked_differences"] == 0 and not report["exact"]
    assert report["layout"]["local_404"][1] == -0x400 and report["layout"]["local_408"][1] == -0x404
    solved, exact = match_debug.solve_frame(session, STARTER_004FCD10, 0x004FCD10, log=lambda *_: None)
    assert exact
    assert "local_408" not in solved


def _write(directory, text):
    path = directory / "fn_004fcd10.c"
    path.write_text(text, encoding="utf-8")
    return path
