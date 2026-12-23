"""Tests for tools/match_shapes.py: locals that are pieces of one array or record become that array or record."""
import re

import pytest

from tools import match, match_shapes
from tools.match_decomp import bucket

TABLE = """extern struct team teams[];

void FUN_00401000(int team)
{
#pragma pack(push, 1)
    struct {
        int i;
        char local_10;
        char local_f;
        char local_e;
        char pad_1[1];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 7;
    _f.local_f = 8;
    _f.local_e = 0xff;
    _f.local_c = 1;
    _f.local_8 = 2;
    _f.local_4 = 3;
    for (_f.i = 0; _f.i < 3; _f.i++) {
        teams[_f.i].quality = *(char *)((char *)&_f.local_10 + _f.i);
        teams[_f.i].cash = *(int *)((char *)&_f.local_c + _f.i * 4);
    }
}
"""


def places(text, offsets):
    """The compiler's debug records, as the tool reads them: {local: offset from ebp}."""
    return match_shapes.places(text, offsets)


def test_every_member_of_a_frame_structure_has_a_place():
    found = places(TABLE, {"_f": -20})
    assert found["_f.local_10"].offset == -16 and found["_f.local_e"].offset == -14
    assert found["_f.local_c"].offset == -12 and found["_f.local_c"].size == 4


def test_a_run_of_stores_that_is_read_by_index_is_an_array():
    text = match_shapes.with_arrays(TABLE, {"_f": -20})[0]
    assert "char local_10[3];" in text and "int local_c[3];" in text
    assert "_f.local_10[2] = 0xff;" in text and "_f.local_c[1] = 2;" in text
    assert "teams[_f.i].quality = _f.local_10[_f.i];" in text
    assert "teams[_f.i].cash = _f.local_c[_f.i];" in text
    assert "local_f;" not in text and "local_8" not in text


def test_values_that_are_read_one_by_one_are_no_array():
    text = """void FUN_00401000(void)
{
    int local_10;
    int local_c;
    int local_8;

    local_10 = 1;
    local_c = 2;
    local_8 = 3;
    open_window(local_10, local_c, local_8);
}
"""
    assert match_shapes.with_arrays(text, {"local_10": -16, "local_c": -12, "local_8": -8}) == []


def test_an_index_with_two_strides_is_a_table_with_rows():
    text = """void FUN_00401000(int row, int column)
{
    int local_10;
    int local_c;
    int local_8;
    int local_4;

    local_10 = 1;
    local_c = 2;
    local_8 = 3;
    local_4 = 4;
    use(*(int *)((char *)&local_10 + row * 8 + column * 4));
}
"""
    text = match_shapes.with_arrays(text, {"local_10": -16, "local_c": -12, "local_8": -8, "local_4": -4})[0]
    assert "int local_10[2][2];" in text and "local_10[1][0] = 3;" in text and "use(local_10[row][column]);" in text


def test_stores_at_the_top_become_an_initialiser():
    text = """void FUN_00401000(int team)
{
    int i;
    char quality[6];

    quality[0] = 7;
    quality[1] = 8;
    quality[2] = 9;
    memset(&quality[3], 0, 3);
    use(quality[i]);
}
"""
    assert "    char quality[6] = {7, 8, 9};\n" in match_shapes.with_initialisers(text)[0]
    assert "memset" not in match_shapes.with_initialisers(text)[0]


def test_a_record_filled_at_the_top_gets_an_initialiser():
    text = """void FUN_00401000(int team)
{
    int i;
    struct parts parts;

    parts.newest[0] = 1;
    parts.newest[1] = 2;
    *(short *)&parts.newest[2] = 0;
    parts.weight = 3;
    use(parts.weight);
}
"""
    shapes = match_shapes.Shapes({"parts": [("newest", "char", 1, (4,)), ("weight", "short", 2, ())]})
    text = match_shapes.with_initialisers(text, shapes)[0]
    assert "struct parts parts = {\n        {1, 2},\n        3,\n    };\n" in text and "use(parts.weight);" in text and "newest" not in text


FOUR = "void FUN_00401000(void)\n{\n    int local_10;\n    int local_c;\n    int local_8;\n    int local_4;\n\n    local_10 = 1;\n    local_c = 2;\n    local_8 = 3;\n    local_4 = 4;\n    work();\n}\n"
FOUR_PLACES = {"local_10": -16, "local_c": -12, "local_8": -8, "local_4": -4}


def test_four_values_nobody_reads_are_a_table_unless_their_address_is_passed():
    assert "int local_10[4];" in match_shapes.with_arrays(FOUR, FOUR_PLACES)[0]
    assert match_shapes.with_arrays(FOUR.replace("work()", "work(&local_10)"), FOUR_PLACES) == []


def test_an_initialiser_that_is_there_already_stays_in_front():
    text = "void FUN_00401000(void)\n{\n    char second[2];\n    int i;\n    char first[2] = {1, 2};\n    int j;\n\n    second[0] = 3;\n    second[1] = 4;\n    work();\n}\n"
    for version in match_shapes.with_initialisers(text, match_shapes.Shapes({})):
        assert version.index("{1, 2}") < version.index("{3, 4}")


def test_stores_after_other_work_are_no_initialiser():
    text = "void FUN_00401000(int team)\n{\n    char quality[2];\n\n    work();\n    quality[0] = 7;\n    quality[1] = 8;\n}\n"
    assert match_shapes.with_initialisers(text) == []


RECORD = """#include "track.h"

void FUN_00401000(int i)
{
    char the_text[20];
    struct {
        short local_7e;
        short local_7c;
    } record_a;

    strcpy((int)the_text, "Imola");
    record_a.local_7e = 8;
    record_a.local_7c = 1;
    tracks[i] = *(struct place *)the_text;
}
"""


def test_locals_that_are_copied_as_one_record_are_that_record():
    headers = match_shapes.Shapes({"place": [("name", "char", 1, (20,)), ("id", "short", 2, ()), ("laps", "short", 2, ())]})
    text = match_shapes.with_records(RECORD, {"the_text": -24, "record_a": -4}, headers)[0]
    name = re.search(r"struct place (\w*place\w*);", text)[1]
    assert bucket(name) == bucket("the_text") and "record_a" not in text and "the_text" not in text
    assert 'strcpy((int)%s.name, "Imola");' % name in text
    assert "%s.id = 8;" % name in text and "%s.laps = 1;" % name in text and "tracks[i] = %s;" % name in text


PLACE = {"place": [("minutes", "char", 1, ()), ("seconds", "char", 1, ()), ("fraction", "short", 2, ())]}


def test_a_buffer_that_only_holds_a_record_is_that_record():
    text = """void FUN_00401000(int i)
{
    unsigned int local_8[1];

    *(struct place *)(local_8) = tracks[i];
    tracks[i + 1] = *(struct place *)(local_8);
}
"""
    text = match_shapes.with_records(text, {"local_8": -8}, match_shapes.Shapes(PLACE))[0]
    name = re.search(r"struct place (\w*place\w*);", text)[1]
    assert "%s = tracks[i];" % name in text and "tracks[i + 1] = %s;" % name in text


def test_an_array_inside_a_record_gives_its_elements_to_the_members():
    text = """void FUN_00401000(int i)
{
    struct {
        char local_8[2];
        short local_6;
    } record_a;

    record_a.local_8[0] = 1;
    record_a.local_8[1] = 2;
    record_a.local_6 = 3;
    *(struct place *)record_a.local_8 = tracks[i];
}
"""
    text = match_shapes.with_records(text, {"record_a": -8}, match_shapes.Shapes(PLACE))[0]
    name = re.search(r"struct place (\w*place\w*);", text)[1]
    assert all("%s.%s;" % (name, item) in text for item in ("minutes = 1", "seconds = 2", "fraction = 3"))
    assert "%s = tracks[i];" % name in text and "record_a" not in text


def test_a_record_may_be_declared_in_the_file_and_read_through_casts():
    text = """struct work { short design; short mechanics; short engineering; short unknown_06; };

int FUN_00401000(int team)
{
    char local_8[4];
    short local_4;

    *(struct work *)local_8 = work_on_line(team);
    return *(short *)local_8 + *(short *)((local_8 + 2)) + local_4;
}
"""
    text = match_shapes.with_records(text, {"local_8": -8, "local_4": -4}, match_shapes.Shapes({}))[0]
    name = re.search(r"    struct work (\w+);", text)[1]
    assert "%s = work_on_line(team);" % name in text
    assert "return {0}.design + {0}.mechanics + {0}.engineering;".format(name) in text


def test_a_store_that_clears_two_bytes_of_a_record_keeps_its_width():
    text = """void FUN_00401000(int i)
{
    struct {
        char local_8[2];
        short local_6;
        short local_4;
    } record_a;

    record_a.local_6 = 0;
    record_a.local_4 = 3;
    *(struct parts *)&record_a.local_8 = tracks[i];
}
"""
    shapes = match_shapes.Shapes({"parts": [("newest", "char", 1, (4,)), ("weight", "short", 2, ())]})
    text = match_shapes.with_records(text, {"record_a": -8}, shapes)[0]
    name = re.search(r"struct parts (\w+);", text)[1]
    assert "*(short *)&%s.newest[2] = 0;" % name in text and "%s.weight = 3;" % name in text


def test_an_unsigned_copy_says_that_the_stepped_variable_is_unsigned():
    text = "extern char picture;\n\nvoid FUN_00401000(void)\n{\n    unsigned char local_4;\n\n    local_4 = picture;\n    picture++;\n    if (local_4 == 5) {\n        picture = 0;\n    }\n}\n"
    assert any("extern unsigned char picture;" in version and "if (picture++ == 5) {" in version for version in match_shapes.with_steps(text))


def test_an_array_can_keep_its_address_sums():
    versions = match_shapes.with_arrays(TABLE, {"_f": -20})
    assert any("*(int *)((char *)&_f.local_c[0] + _f.i * 4)" in version and "int local_c[3];" in version for version in versions)


WORDS = """void FUN_00401000(int i)
{
    char local_10[16];

    memset(local_10, 0, 0x10);
    *(int *)local_10 = 1;
    *(int *)((local_10 + 8)) = 2;
    use(*(int *)(local_10 + i * 4), *(int *)(local_10 + i * 4 + 4));
}
"""


def test_a_buffer_that_is_only_read_as_words_is_an_array_of_words():
    text = match_shapes.with_types(WORDS)[0]
    assert "int local_10[4];" in text and "memset(local_10, 0, 0x10);" in text
    assert "    local_10[0] = 1;" in text and "    local_10[2] = 2;" in text
    assert "use(local_10[i], local_10[i + 1]);" in text


@pytest.mark.parametrize("other", ["*(short *)local_10 = 1;", "strcpy((int)(local_10 + 4), 1);", "local_10[3] = 0;", "*(int *)(local_10 + i) = 1;"])
def test_a_buffer_with_other_uses_stays_a_buffer(other):
    assert match_shapes.with_types(WORDS.replace("*(int *)local_10 = 1;", other)) == []


def test_a_copy_made_only_for_a_step_and_a_test_goes():
    text = "void FUN_00401000(void)\n{\n    unsigned char local_4;\n\n    local_4 = picture;\n    picture++;\n    if (local_4 == 5) {\n        picture = 0;\n    }\n}\n"
    text = match_shapes.with_steps(text)[0]
    assert "if (picture++ == 5) {" in text and "local_4" not in text


def test_a_copy_that_is_read_again_stays():
    text = "void FUN_00401000(void)\n{\n    int local_4;\n\n    local_4 = n;\n    n++;\n    if (local_4 == 5) {\n        use(local_4);\n    }\n}\n"
    assert match_shapes.with_steps(text) == []


STRINGS = """#include "track.h"
extern unsigned char text_buffer;
extern char title_buffer[];
extern int app_instance;

void FUN_00401000(int x)
{
    int title;
    int text_2;
    struct {
        int text_3;
        int row;
    } _f;

    _f.row = 4;
    LoadStringA(app_instance, 0x12ef, (int)title_buffer, 0xff);
    title = (int)title_buffer;
    LoadStringA(app_instance, x + 3, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    show_message(1, text_2, title, 0);
    LoadStringA(app_instance, 7, &text_buffer, 0xff);
    _f.text_3 = (int)&text_buffer;
    draw_text(_f.text_3, x, _f.row, 0);
}
"""


def test_a_string_that_only_one_call_uses_is_loaded_in_the_call():
    text = match_shapes.with_strings(STRINGS)[0]
    assert "    show_message(1, load_text(x + 3), load_title(0x12ef), 0);\n    draw_text(load_text(7), x, _f.row, 0);\n" in text
    assert "text_2" not in text and "text_3" not in text and "int title;" not in text and "LoadStringA(" not in text
    assert '#include "text.h"' in text and "extern unsigned char text_buffer[];" in text and "int row;" in text


def test_a_string_that_is_used_twice_or_later_keeps_its_variable():
    twice = STRINGS.replace("draw_text(_f.text_3, x", "draw_text(_f.text_3, _f.text_3")
    assert "_f.text_3 = (int)&text_buffer;" in match_shapes.with_strings(twice)[0]
    later = STRINGS.replace("    draw_text(_f.text_3", "    if (x) {\n        x = 1;\n    }\n    draw_text(_f.text_3")
    assert "_f.text_3 = (int)&text_buffer;" in match_shapes.with_strings(later)[0]


def test_a_frame_whose_last_member_goes_goes_too():
    text = match_shapes.with_strings(STRINGS.replace("        int row;\n", "").replace("    _f.row = 4;\n", "").replace("_f.row", "9"))[0]
    assert "struct {" not in text and "_f" not in text


CHOICE = """extern int ui_mode;

void FUN_00401000(int row)
{
    int y;
    int value;

    if (row < 0xd) {
        y = row << 4;
    }
    else {
        y = (row - 0xd) << 4;
    }
    draw(1, y + 3);
    if (ui_mode == 10) {
        value = panel_controls[panel_control].value;
    }
    else {
        value = page_controls[active_control].value;
    }
    if (value == 4) {
        draw(2, 0);
    }
}
"""


def test_a_value_chosen_for_the_next_statement_is_chosen_in_it():
    text = match_shapes.with_choices(CHOICE)[0]
    assert "    draw(1, (row < 0xd ? row << 4 : (row - 0xd) << 4) + 3);\n    if (chosen_value() == 4) {\n" in text
    assert "int y;" not in text and "int value;" not in text and '#include "control.h"' in text


def test_a_chosen_value_that_is_used_again_keeps_its_variable():
    text = match_shapes.with_choices(CHOICE.replace("draw(2, 0)", "draw(2, y)"))[0]
    assert "y = row << 4;" in text and "chosen_value() == 4" in text


def test_a_chosen_value_that_a_loop_test_uses_keeps_its_variable():
    assert match_shapes.with_choices(CHOICE.replace("if (value == 4)", "while (value == 4)").replace("draw(1, y + 3)", "while (y + 3)")) == []


def test_one_or_zero_is_the_condition_itself():
    texts = match_shapes.with_choices(CHOICE.replace("row < 0xd", "row < 0xd || row == 20").replace("y = row << 4", "y = 1").replace("y = (row - 0xd) << 4", "y = 0"))
    assert "draw(1, (row < 0xd || row == 20) + 3);" in texts[0] and "(row < 0xd || row == 20 ? 1 : 0) + 3" in texts[1]


def test_a_step_may_stand_inside_any_statement():
    text = "void FUN_00401000(void)\n{\n    int local_4;\n    int count;\n\n    local_4 = count;\n    count++;\n    copy(rows[local_4], 7);\n}\n"
    assert "    copy(rows[count++], 7);\n" in match_shapes.with_steps(text)[0]


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_an_initialised_table_compiles_to_the_oracle_bytes():
    """walking_figure_step holds a table of 24 pictures that nothing reads."""
    text = (match.SRC / "fn_0047e0e0.c").read_text(encoding="utf-8")
    assert "[24] = {0, 1, 2, 3, 4, 7, 5, 6," in text and "local_" not in text
    assert (match.SRC / "fn_0047e0e0.c") in match.Session().exact_sources([match.SRC / "fn_0047e0e0.c"])
