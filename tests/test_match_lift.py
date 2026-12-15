"""Tests for the store-table lifter in tools/match_lift.py."""
import pytest

from tools import match, match_lift

VA = 0x00431CA0


def instructions(*texts):
    return [(VA + 8 * number, b"\x90" * 8, text) for number, text in enumerate(texts)]


FRAME = ("push ebp", "mov ebp, esp", "sub esp, 4", "push ebx", "push esi", "push edi")
END = ("pop edi", "pop esi", "pop ebx", "leave", "ret")
CHAIN_174 = ("mov ecx, eax", "shl eax, 3", "sub eax, ecx", "lea eax, [eax + eax*4]", "lea eax, [eax + eax*4]", "sub eax, ecx")


def test_multiplier_follows_the_strength_reduced_chain():
    assert match_lift.multiplier(CHAIN_174) == 174
    assert match_lift.multiplier(("lea eax, [eax + eax*8]", "shl eax, 4")) == 144
    with pytest.raises(match_lift.Unsupported):
        match_lift.multiplier(("xor eax, eax",))


def test_lift_writes_one_statement_per_store_pattern():
    source = match_lift.lift(instructions(*FRAME, "mov byte ptr [0x6adb2a], 0x23", "mov word ptr [0x6adb40], 0x33",
                                          "mov dword ptr [ebp - 4], 1", "mov eax, dword ptr [ebp - 4]", *CHAIN_174,
                                          "mov word ptr [eax + 0x6adb40], 0", "inc dword ptr [ebp - 4]", *END), VA, [])
    body = source.split("{", 1)[1]
    assert "    DAT_006adb2a = 0x23;\n" in body
    assert "    *(short *)&DAT_006adb40 = 0x33;\n" in body
    assert "    local_4 = 0x1;\n" in body
    assert "    *(short *)(&DAT_006adb40 + local_4 * 174) = 0x0;\n" in body
    assert "    local_4++;\n" in body
    assert "extern unsigned char DAT_006adb2a;" in source and "void FUN_00431ca0(void)" in source


def test_relocated_immediates_become_addresses():
    code = instructions(*FRAME[:2], *FRAME[3:], "mov dword ptr [0x6adb24], 0x5b8d80", *END)
    address = code[5][0]
    source = match_lift.lift(code, VA, [address + 4])
    assert "*(int *)&DAT_006adb24 = (int)&DAT_005b8d80;" in source


def test_unsupported_instructions_stop_the_lift():
    with pytest.raises(match_lift.Unsupported):
        match_lift.lift(instructions(*FRAME[:2], *FRAME[3:], "call 0x401000", *END), VA, [])
