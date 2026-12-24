"""Tests for tools/match_variables.py: naming parameters and locals after what they hold."""
import re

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


def test_locals_are_listed_as_declared_when_one_has_a_structure_of_its_own():
    """The order decides which of two locals in one bucket gets the higher stack slot."""
    function = match_variables.Function(
        "void FUN_00401000(void)\n{\n    int first;\n    struct {\n        int member;\n        short second;\n    } record;\n    int second;\n\n"
        "    second = 1;\n    first = second;\n}\n")
    assert [name for name, _ in function.locals] == ["first", "record", "second"]


def test_no_local_keeps_a_name_that_a_tool_gave():
    """Names say what a value is; local_8, auStack_c, iVar1 and tmp3 only say where a tool found it."""
    given = re.compile(r"(?:(?:the|this)_)?(?:local_\w+|[a-z]{1,3}Stack\w*|[a-z]{1,3}Var\d+\w*|tmp\d+)$")
    found = []
    for path in match.source_files():
        function = match_variables.Function(path.read_text(encoding="utf-8"))
        members = [member for fields in function.fields.values() for member, _ in fields]
        found += [(path.stem, name) for name in [name for name, _ in function.locals] + members if given.match(name)]
    assert found == []


# Locals whose name is right although some use of them looks like another meaning, with the reason.
NAMED_RIGHT = {
    ("set_up_control", "the_width"): "right - left of the control; half of what remains is added to left",
    ("start_link_game", "player_a"): "counts the players of the link; the last loop names each one after the team with the same number",
    ("draw_panel_heading", "the_text"): "the part of the heading behind the colon that strchr finds",
}


def test_a_local_that_claims_another_meaning_is_a_conflict():
    found = meanings("void FUN_00401000(int team)\n{\n    int the_driver;\n    int width_2;\n    int i;\n    int x;\n\n"
                     "    x = drivers[team].salary;\n    the_driver = cars[3].team;\n    teams[the_driver].cash = teams[i].cash;\n    width_2 = draw_text(1, x, 3, 0);\n"
                     "    draw_text(1, width_2, 3, 0);\n}\n", "void FUN_00402000(int driver, int param_2)\n{\n    drivers[driver].salary = param_2;\n    engines[param_2].width = 1;\n}\n")
    found.roles["FUN_00402000"].update(a="width")
    assert match_variables.conflicts(found) == [("FUN_00401000", "the_driver", "team"), ("FUN_00401000", "width_2", "x")]
    assert match_variables.conflicts(found, {("FUN_00401000", "the_driver"), ("FUN_00401000", "width_2")}) == []


def test_no_local_claims_a_meaning_that_the_code_contradicts():
    """Suffixes that settle a stack slot are fine; a driver that indexes the teams is not."""
    found = match_variables.all_meanings()
    assert match_variables.conflicts(found, NAMED_RIGHT) == []


def test_no_name_doubles_a_tool_prefix():
    """rename adds the_/this_ itself, so a word that already starts with one must not reach a local."""
    doubled = re.compile(r"^(?:the|this)_(?:the_|this_)")
    found = []
    for path in match.source_files():
        function = match_variables.Function(path.read_text(encoding="utf-8"))
        names = [name for name, _ in function.locals] + list(function.parameters)
        found += [(path.stem, name) for name in names if name and doubled.match(name)]
    assert found == []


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


def roles_of(body, locals_="int local_8;"):
    return meanings("void FUN_00401000(int team)\n{\n    %s\n\n%s}\n" % (locals_, body)).roles["FUN_00401000"]


def test_a_value_stored_in_a_member_is_what_the_member_is():
    assert roles_of("    teams[team].quality = local_8;\n")["local_8"] == "quality"
    assert roles_of("    teams[team].quality = local_8[team];\n", "char local_8[13];")["local_8"] == "quality"


@pytest.mark.parametrize("body,role", [
    ("    local_8 = raced_track;\n    use(local_8);\n", "raced_track"),
    ("    local_8 = 0;\n    if (use()) {\n        local_8 = 1;\n    }\n    if (local_8 != 0) {\n        use();\n    }\n", "flag"),
    ("    local_8 = cars[1].race_fraction + (cars[1].race_minutes * 0x3c + cars[1].race_seconds) * 0x3e8;\n    use(local_8);\n", "time"),
    ("    local_8 = teams[team].line_progress[2] / 0xa * 3 + 5;\n    use(local_8);\n", "line_progress"),
    ("    local_8 = mouse_y - 0x66;\n    use(local_8);\n", "y"),
    ("    local_8 = 7;\n", "unread"),
    ("    local_8 = page_controls[team].right - left;\n    use(local_8);\n", "width"),
    ("    local_8 = page_controls[team].bottom - the_top;\n    use(local_8);\n", "height"),
    ("    local_8 = strlen((int)name);\n    use(local_8);\n", "length"),
    ("    local_8 = lparam & 0xffff;\n    use(local_8);\n", "low_word"),
    ("    local_8 = (unsigned int)lparam >> 0x10 & 0xffff;\n    use(local_8);\n", "high_word"),
    ("    local_8 = tag_players[team].x;\n    use(local_8);\n", "x"),
    ("    local_8 = order[team];\n    order[team] = order[team + 1];\n    order[team + 1] = local_8;\n", "swap"),
    ("    local_8 = 0;\n    if (order[team] > local_8) {\n        local_8 = order[team];\n    }\n    use(local_8);\n", "highest"),
])
def test_weak_evidence_names_what_nothing_else_explains(body, role):
    assert roles_of(body)["local_8"] == role


def test_a_place_with_a_margin_is_still_a_place():
    caller = "void FUN_00401000(void)\n{\n    int local_8;\n\n    local_8 = 7;\n    draw_text(1, 2, local_8 + 0x10);\n}\n"
    found = match_variables.Meanings([caller], known={"draw_text": (None, ["text", "x", "y"])}, named=set())
    assert found.roles["FUN_00401000"]["local_8"] == "y"


def test_weak_evidence_gives_way_and_does_not_spread():
    assert roles_of("    local_8 = raced_track;\n    cars[local_8].lap = 0;\n")["local_8"] == "car"
    callee = "void FUN_00402000(int param_1)\n{\n    DAT_00700000 = param_1;\n}\n"
    caller = "void FUN_00401000(void)\n{\n    int local_8;\n\n    local_8 = raced_track;\n    FUN_00402000(local_8);\n}\n"
    assert meanings(callee, caller).roles["FUN_00402000"] == {}


@pytest.mark.parametrize("use", ["send_packet(1, (int)&the_packet.kind, 8);", "send_packet(1, the_packet.name, 8);", "use(&the_packet);", "*(struct block_8 *)&the_packet.kind = other;"])
def test_a_member_that_is_sent_with_its_structure_is_not_unread(use):
    packet = "struct {\n        int kind;\n        int local_4;\n        char name[8];\n    } the_packet;"
    body = "    the_packet.local_4 = 7;\n    %s\n"
    assert "the_packet.local_4" not in roles_of(body % use, packet)
    assert roles_of(body % "use(the_packet.kind);", packet)["the_packet.local_4"] == "unread"


def test_a_value_above_a_local_that_is_passed_by_address_may_be_part_of_it():
    """connect_to_player hands over a record that the source once had in pieces. player lies right below local_8."""
    body = "    local_8 = 0x4b00;\n    join(&player);\n"
    assert "local_8" not in roles_of(body, "int local_8;\n    int player;")
    assert roles_of(body + "    use(n9);\n", "int local_8;\n    int n9;\n    int player;")["local_8"] == "unread"


def test_a_sum_of_thousandths_is_a_time_whatever_else_the_variable_holds():
    body = "    local_8 = cars[1].race_fraction;\n    local_8 = cars[1].race_fraction + (cars[1].race_minutes * 0x3c + cars[1].race_seconds) * 0x3e8;\n    use(local_8);\n"
    assert roles_of(body)["local_8"] == "time"


def test_a_value_whose_address_is_taken_may_be_read():
    assert "local_8" not in roles_of("    local_8 = 7;\n    use(&local_8);\n")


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
    """fn_00404f90 has two plain locals. Give them placeholder names in the same slots, then let the pass name them."""
    source = match.SRC / "fn_00404f90.c"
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


READ_BY_A_PERSON = "int fn(int param_1)\n{\n    struct { int local_18; } _f;\n    int local_8;\n    int team_2;\n    int local_c;\n    _f.local_18 = param_1;\n    local_8 = team_2;\n    local_c = local_8;\n    return local_c;\n}\n"


def test_names_given_by_a_reader_replace_any_name_and_keep_every_slot():
    given = {"local_18": ["share"], "local_8": ["points", "score", "total"], "local_c": ["place", "rank", "standing"], "param_1": ["driver"]}
    text, changes = match_variables.named_by_hand(READ_BY_A_PERSON, given)
    before, after = (match_variables.Function(item) for item in (READ_BY_A_PERSON, text))
    assert after.parameters == ["driver"] and "_f.share = driver;" in text
    assert "local_" not in text and set(changes) == {"_f.local_18", "local_8", "local_c", "param_1"}
    assert slots([name for name, _ in before.locals]) == slots([name for name, _ in after.locals])


def test_a_synonym_beats_a_number_behind_the_first_choice():
    text = "int fn(void)\n{\n    int local_8;\n    int local_c;\n    local_8 = local_c;\n    return local_8;\n}\n"
    words = ["points", "score", "total", "sum", "amount", "result", "tally", "count_so_far"]
    new, _ = match_variables.named_by_hand(text, {"local_8": words, "local_c": ["start", "origin", "first", "base", "beginning"]})
    assert not any(part.endswith(("_2", "_3")) for part, _ in match_variables.Function(new).locals)


def test_a_name_that_is_not_in_the_function_is_refused():
    with pytest.raises(ValueError, match="local_99"):
        match_variables.named_by_hand(READ_BY_A_PERSON, {"local_99": ["points"]})


def test_the_locals_after_an_array_of_structures_are_read():
    function = match_variables.Function(
        "int f(void)\n{\n    int a;\n    struct {\n        int x;\n        short y;\n    } drawn[39];\n    int b;\n    struct car *c;\n\n    b = drawn[a].x;\n    return b;\n}\n")
    assert [name for name, _ in function.locals] == ["a", "drawn", "b", "c"]
    assert [name for name, _ in function.fields["drawn"]] == ["x", "y"]
