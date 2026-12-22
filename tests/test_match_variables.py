"""Tests for tools/match_variables.py: naming parameters and locals after what they hold."""
import pytest

from tools import match, match_read, match_variables
from tools.match_decomp import bucket

KNOWN = {"draw_text": ("x", ["text", "x", "y", "font"]), "find_driver": ("driver_number", ["team", "seat"]),
         "find_designer": ("designer", ["team"]), "find_mechanic": ("mechanic", ["team"]),
         "handle_message": (None, ["handle", "message", "wparam", "lparam"])}


def meanings(*texts):
    return match_variables.Meanings(texts, known=KNOWN)


def slots(names):
    """The order in which the compiler gives stack slots to locals declared in this order."""
    return sorted(range(len(names)), key=lambda place: (bucket(names[place]), -place))


def test_a_statement_is_not_a_declaration():
    function = match_variables.Function(
        "void FUN_00401000(int param_1)\n{\n    int local_8;\n    char *pcVar1;\n\n    glyph_x = 3;\n    local_8 = 1;\n"
        "    if (param_1) {\n        glyph_y = 4;\n    }\n}\n")
    assert [name for name, _ in function.locals] == ["local_8", "pcVar1"]


def test_a_definition_may_start_on_the_line_above_its_name():
    function = match_variables.Function(
        "extern int DAT_00700000;\nint draw_text(int a);\n\nunsigned int\nFUN_00401000(char *param_1, int param_2,\n    int param_3)\n{\n    return 1;\n}\n")
    assert function.name == "FUN_00401000"
    assert function.parameters == ["param_1", "param_2", "param_3"]


def test_core_sees_through_casts_and_operand_order_pins():
    for spelling in ("param_1", "(int)param_1", "(&param_1)[0]", "((&param_1)[0] + 0)", "(int)(char)(param_1)", "0 + param_1", "(HWND)param_1"):
        assert match_variables.core(spelling) == "param_1", spelling
    assert match_variables.core("(a) + (b)") == "(a) + (b)"


def test_meaning_comes_from_the_table_a_variable_indexes():
    found = meanings("int FUN_00401000(int param_1, int param_2)\n{\n    int local_8;\n\n"
                     "    local_8 = cars[param_1 * 3 + param_2].driver;\n    return chassis[param_1][param_2].weight;\n}\n")
    assert found.roles["FUN_00401000"] == {"param_1": "team", "param_2": "seat", "local_8": "driver"}


def test_meaning_spreads_through_calls_in_both_directions():
    callee = "void FUN_00401000(int param_1, int param_2)\n{\n    draw_text(param_1, param_2, 3, 0);\n}\n"
    caller = "void FUN_00402000(int param_1)\n{\n    FUN_00401000(param_1, 5);\n    FUN_00403000(player_team);\n}\n"
    other = "void FUN_00403000(int param_1)\n{\n    DAT_00700000 = param_1;\n}\n"
    roles = meanings(callee, caller, other).roles
    assert roles["FUN_00401000"] == {"param_1": "text", "param_2": "x"}
    assert roles["FUN_00402000"] == {"param_1": "text"}
    assert roles["FUN_00403000"] == {"param_1": "team"}


def test_window_message_words_do_not_spread_from_a_caller():
    window = "int FUN_00401000(int param_1, int param_2, int param_3, int param_4)\n{\n    FUN_00402000(param_3);\n    return handle_message(param_1, param_2, param_3, param_4);\n}\n"
    key = "void FUN_00402000(int param_1)\n{\n    DAT_00700000 = param_1;\n}\n"
    roles = meanings(window, key).roles
    assert roles["FUN_00401000"]["param_3"] == "wparam"
    assert roles["FUN_00402000"] == {}


def test_a_variable_reused_for_several_kinds_of_staff_is_a_person():
    found = meanings("void FUN_00401000(int param_1)\n{\n    int iVar1;\n\n    iVar1 = find_designer(param_1);\n    designers[iVar1].morale++;\n"
                     "    iVar1 = find_mechanic(param_1);\n    mechanics[iVar1].morale++;\n    iVar1 = find_driver(param_1, 0) - 1;\n    drivers[iVar1].morale++;\n}\n")
    assert found.roles["FUN_00401000"]["iVar1"] == "person"


def test_a_test_in_front_of_show_area_asks_whether_to_redraw():
    found = meanings("void FUN_00401000(int param_1, int param_2)\n{\n    if (param_2 != 0) {\n        show_area(1, 2, 3, 4);\n    }\n    if (param_1 != 0) {\n        stop();\n    }\n}\n")
    assert found.roles["FUN_00401000"] == {"param_2": "redraw"}


def test_new_names_keep_every_local_in_its_stack_slot():
    names = ["pp", "mm", "local_8", "iVar1", "ii", "local_c_g"]
    roles = {"pp": "team", "mm": "text", "local_8": "text", "iVar1": "#counter", "ii": "driver", "local_c_g": "x"}
    changes = match_variables.rename_locals(names, roles, {"team", "x"})
    renamed = [changes.get(name, name) for name in names]
    assert slots(renamed) == slots(names)
    assert len(set(renamed)) == len(names) and not {"team", "x"} & set(renamed)
    assert set(changes) == set(names)


def test_names_people_chose_are_left_alone():
    assert match_variables.rename_locals(["result", "retries"], {"result": "team", "retries": "car"}, set()) == {}
    assert match_variables.rename_free(["dialog", "param_2"], {"dialog": "handle", "param_2": "text"}, set()) == {"param_2": "text"}


SOURCE = """extern int team;
int draw_text(int param_1, int param_2, int param_3, int param_4);

void FUN_00401000(int param_1, int param_2)
{
    struct {
        int local_8;
        int local_4;
    } _f;

    _f.local_8 = &text_buffer;
    _f.local_4 = teams[param_1].field_010; // param_1
    draw_text(_f.local_8, _f.local_4, DAT_00700000.param_2, 0);
    draw_text("param_1", param_2, 1, 2);
}
"""


def test_proposal_renames_parameters_members_and_prototypes_but_not_strings():
    text = match_variables.proposals(SOURCE, meanings(SOURCE))[0]
    assert "int draw_text(int text, int x, int y, int font);" in text
    assert "void FUN_00401000(int other_team, int x)" in text  # the file has a global called team
    assert "int text;\n        int x;\n    } _f;" in text
    assert "_f.x = teams[other_team].field_010; // param_1" in text
    assert 'draw_text("param_1", x, 1, 2);' in text and "DAT_00700000.param_2" in text


def test_a_named_declaration_never_repeats_a_name_it_keeps():
    text = "int draw_text(int param_1, int text, int param_3);\n\nvoid FUN_00401000(void)\n{\n    draw_text(1, 2, 3);\n}\n"
    found = match_variables.Meanings([text], known={"draw_text": (None, ["text", None, "text"])})
    assert "int draw_text(int text_2, int text, int text_3);" in match_variables.proposals(text, found)[0]


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_renamed_locals_compile_to_the_same_bytes(tmp_path):
    """fn_004c17b0 has two plain locals. Give them placeholder names in the same slots, then let the pass name them."""
    source = match.SRC / "fn_004c17b0.c"
    original = source.read_text(encoding="utf-8")
    function = match_variables.Function(original)
    names = [name for name, _ in function.locals]
    plain = [next(name for name in ("%sVar%d" % (prefix, count) for prefix in ("i", "u", "pc") for count in range(100)) if bucket(name) == bucket(old))
             for old in names]
    assert len(set(plain)) == len(names)
    ugly = match_variables.replaced(original, dict(zip(names, plain)))
    copy = tmp_path / source.name
    copy.write_text(ugly, encoding="utf-8")
    versions = match_variables.proposals(ugly, match_variables.Meanings([ugly]))
    assert not any(name in versions[0] for name in plain)
    assert match_read.settle(match.Session(), {copy: versions}) == {copy: 0}
