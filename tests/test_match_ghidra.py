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


from tools.match_ghidra import global_type, needed_prelude, normalise_body


def test_partial_variable_access_becomes_a_typed_pointer_at_the_byte_offset():
    assert normalise_body("DAT_006b1024._1_1_ = 0xe;\n") == "(*(unsigned char *)((char *)&DAT_006b1024 + 1)) = 0xe;\n"
    assert normalise_body("x = local_2e0._2_2_;\n") == "x = (*(unsigned short *)((char *)&local_2e0 + 2));\n"
    assert normalise_body("y = v._0_4_;\n") == "y = (*(unsigned int *)((char *)&v + 0));\n"


def test_ghidra_ram_names_become_data_globals():
    assert normalise_body("local_14 = uRam006e57cc;\n") == "local_14 = DAT_006e57cc;\n"


def test_long_long_casts_become_32_bit_integer_casts():
    assert normalise_body("a = (short)((ulonglong)b % 1000);\n") == "a = (short)((unsigned int)b % 1000);\n"
    assert normalise_body("a = ((longlong)c & 0xffffffffU);\n") == "a = ((int)c & 0xffffffffU);\n"


def test_function_addresses_passed_as_values_are_cast_to_void_pointers():
    body = "DialogBoxParamA(h,name,w,FUN_00412fd0,0);\nwc.lpfnWndProc = FUN_004f5950;\nFUN_00412fd0(1);\n"
    assert normalise_body(body) == ("DialogBoxParamA(h,name,w,(void *)FUN_00412fd0,0);\nwc.lpfnWndProc = (void *)FUN_004f5950;\n"
                                    "FUN_00412fd0(1);\n")


def test_label_before_closing_brace_gets_an_empty_statement():
    assert normalise_body("  if (x) {\n    goto LAB_1;\n  }\nLAB_1:\n}\n") == "  if (x) {\n    goto LAB_1;\n  }\nLAB_1: ;\n}\n"


def test_global_called_through_is_declared_as_a_function_pointer():
    assert global_type("DAT_006be6f0", {}, False, "(*DAT_006be6f0)();") == "int (*DAT_006be6f0)()"


def test_prelude_adds_only_the_type_names_the_body_uses():
    prelude = needed_prelude("time_t t; HDROP d; MCIERROR e; FILE *f;")
    assert "#include <stdio.h>" in prelude and "#include <time.h>" in prelude
    assert "typedef HANDLE HDROP;" in prelude and "typedef DWORD MCIERROR;" in prelude
    assert needed_prelude("int x;") == ""


def test_case_label_before_closing_brace_gets_an_empty_statement():
    assert normalise_body("    case '9':\n    }\n") == "    case '9': ;\n    }\n"


def test_string_labels_with_punctuation_become_identifiers():
    assert normalise_body("f(s_dZPF<2(_00718770[param_1]);\n") == "f(s_str_00718770[param_1]);\n"
    assert normalise_body("f(s_____>_0071a024,1);\n") == "f(s_str_0071a024,1);\n"
    assert normalise_body("f(s_Benetton_006f0010);\n") == "f(s_Benetton_006f0010);\n"


def test_global_dereferenced_directly_is_declared_as_a_pointer():
    assert global_type("DAT_006ba6f4", {}, False, "*DAT_006ba6f4 = *param_6;") == "int *DAT_006ba6f4"
    assert global_type("DAT_006ba6f4", {}, False, "x = y * DAT_006ba6f4;") == "unsigned char DAT_006ba6f4"


from tools.match_ghidra import keeps_existing_starter


def test_a_better_existing_starter_is_kept():
    tuned = {"score": 0.775, "masked": 0.979, "masked_differences": 62, "exact": False, "error": None}
    assert keeps_existing_starter(tuned, 0.70, {"masked": 0.90, "masked_differences": 245})
    assert not keeps_existing_starter(tuned, 0.80, {"masked": 0.99, "masked_differences": 10})
    assert keeps_existing_starter({"score": 0.9, "exact": False, "error": None}, 0.7, None)
    assert not keeps_existing_starter(None, 0.1, None)
    assert not keeps_existing_starter({"score": 0.0, "exact": False, "error": "C2224"}, 0.1, None)
