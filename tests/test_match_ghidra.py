"""Tests for Ghidra pseudocode conversion helpers."""

from tools.match_ghidra import prototype_for_call_arity


def test_prototype_for_call_arity_uses_an_unprototyped_declaration_when_ghidra_invents_parameters():
    prototype = "int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);"
    assert prototype_for_call_arity(prototype, 2) == "int FUN_004039a0();"


def test_prototype_for_call_arity_keeps_a_matching_prototype():
    prototype = "int FUN_004039a0(byte *param_1,int param_2);"
    assert prototype_for_call_arity(prototype, 2) == prototype
