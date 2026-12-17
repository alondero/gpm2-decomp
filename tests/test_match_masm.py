"""Tests for the whole-function assembly scaffold lifter in tools/match_masm.py."""
from pathlib import Path

import pytest

from tools import match, match_masm

ORACLE = Path(__file__).resolve().parents[1] / "GPM2" / "GPM2.EXE"


@pytest.fixture(scope="module")
def session():
    if not ORACLE.is_file():
        pytest.skip("oracle executable not present")
    return match.Session()


def test_hex_literals_use_masm_spelling():
    assert match_masm.masm_numbers("cmp eax, 0x7f") == "cmp eax, 07fh"
    assert match_masm.masm_numbers("mov dword ptr [ebp - 0xc], 0xffffffff") == "mov dword ptr [ebp - 0ch], 0ffffffffh"
    assert match_masm.masm_numbers("sub esp, 8") == "sub esp, 8"
    assert match_masm.masm_numbers("mov eax, dword ptr DAT_0065125c[eax*2]") == "mov eax, dword ptr DAT_0065125c[eax*2]"


def test_flow_finds_a_jump_table_as_data(session):
    layout = match_masm.discover(session, 0x004653A0)
    assert layout.data == [(0x00465440, 0x00465450)]
    assert {0x004653E9, 0x004653F8, 0x00465411, 0x0046541C} <= layout.labels


def test_flow_finds_a_dword_table_followed_by_a_byte_index_table(session):
    layout = match_masm.discover(session, 0x00411BF0)
    assert layout.data == [(0x00411C73, 0x00411CA0)]
    assert 0x00411C87 in layout.labels


def test_switch_functions_lift_to_exact_assembly(session, tmp_path, monkeypatch):
    if match.find_assembler(match.load_config()) is None:
        pytest.skip("no assembler installed")
    monkeypatch.setattr(match, "OUT", tmp_path)
    results = match_masm.lift_and_check(session, [0x004653A0, 0x00411BF0], write=False)
    assert {va: exact for va, (exact, _, _) in results.items()} == {0x004653A0: True, 0x00411BF0: True}
