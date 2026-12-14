"""Tests for Ghidra pseudocode conversion helpers."""

from tools.match_ghidra import call_arity, prototype_for_call_arity


def test_prototype_for_call_arity_uses_an_unprototyped_declaration_when_ghidra_invents_parameters():
    prototype = "int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);"
    assert prototype_for_call_arity(prototype, 2) == "int FUN_004039a0();"


def test_prototype_for_call_arity_keeps_a_matching_prototype():
    prototype = "int FUN_004039a0(byte *param_1,int param_2);"
    assert prototype_for_call_arity(prototype, 2) == prototype


def test_call_arity_uses_the_shortest_call_shape():
    body = "FUN_004039a0(1,2,3);" + chr(10) + "FUN_004039a0(1,2);"
    assert call_arity(body, "FUN_004039a0") == 2
