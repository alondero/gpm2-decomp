"""Tests for the assembly scaffold lifter in tools/match_asmlift.py."""
import pytest

from tools import match_asmlift


def name(value):
    return "DAT_%08x" % value


def test_relocated_immediate_becomes_an_offset():
    assert match_asmlift.symbolize("push 0x716350", [0x716350], name) == "push offset DAT_00716350"
    assert match_asmlift.symbolize("mov dword ptr [ebp - 0xc], 0x6dace0", [0x6dace0], name) == \
        "mov dword ptr [ebp - 0xc], offset DAT_006dace0"


def test_relocated_displacement_becomes_an_indexed_symbol():
    assert match_asmlift.symbolize("mov al, byte ptr [eax + 0x6adb58]", [0x6adb58], name) == \
        "mov al, byte ptr DAT_006adb58[eax]"
    assert match_asmlift.symbolize("movsx eax, word ptr [eax*2 + 0x65125c]", [0x65125c], name) == \
        "movsx eax, word ptr DAT_0065125c[eax*2]"
    assert match_asmlift.symbolize("mov dword ptr [0x6973d8], eax", [0x6973d8], name) == "mov dword ptr DAT_006973d8, eax"


def test_both_operands_relocated():
    assert match_asmlift.symbolize("mov dword ptr [0x6973d8], 0x6dace0", [0x6973d8, 0x6dace0], name) == \
        "mov dword ptr DAT_006973d8, offset DAT_006dace0"


def test_unrelocated_address_sized_constant_stays_literal():
    assert match_asmlift.symbolize("mov dword ptr [ebp - 0xc], 0x5b8d80", [], name) == "mov dword ptr [ebp - 0xc], 0x5b8d80"


def test_relocated_value_missing_from_the_text_is_rejected():
    with pytest.raises(ValueError):
        match_asmlift.symbolize("push 0x716350", [0x716354], name)


def test_resymbolize_rewrites_relocated_literals_in_asm_lines_only():
    source = "\n".join([
        "// MATCH: exact",
        "extern int DAT_006adb58;",
        "int FUN_00401000()",
        "{",
        "  x = 0x6dace0;",
        "  _asm push 0x6dace0",
        "  _asm mov al, byte ptr [eax + 0x6adb58]",
        "  _asm mov ecx, 0x5b8d80",
        "}",
        "",
    ])
    result = match_asmlift.resymbolize_source(source, {0x6dace0, 0x6adb58}, set())
    assert "  x = 0x6dace0;" in result
    assert "  _asm push offset DAT_006dace0" in result
    assert "  _asm mov al, byte ptr DAT_006adb58[eax]" in result
    assert "  _asm mov ecx, 0x5b8d80" in result
    assert result.count("extern int DAT_006adb58;") == 1
    assert "extern int DAT_006dace0;\n" in result
    assert result.index("extern int DAT_006dace0;") < result.index("int FUN_00401000()")
