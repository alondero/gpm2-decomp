"""Tests for tools/match_shapes.py: locals that are pieces of one array or record become that array or record."""
import re

import pytest

from tools import match, match_shapes, match_variables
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


def test_a_choice_names_the_variable_before_the_constant():
    assert "(row >= 3 ? row << 4 :" in match_shapes.with_choices(CHOICE.replace("(row < 0xd)", "(3 <= row)"))[0]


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


def function(body, declarations=""):
    return declarations + "\nvoid FUN_00401000(void)\n{\n" + body + "}\n"


def test_a_step_may_stand_in_a_string_number_or_on_a_member():
    text = function("    int number;\n    int old;\n    int line;\n\n    number = line;\n    line++;\n    LoadStringA(app_instance, number, &text_buffer, 0xff);\n"
                    "    old = points[line].heading;\n    --points[line].heading;\n    if (old == 0) {\n        use(1);\n    }\n")
    text = match_shapes.with_steps(text)[0]
    assert "LoadStringA(app_instance, line++, &text_buffer, 0xff);" in text and "if (points[line].heading-- == 0) {" in text
    assert "int number;" not in text and "int old;" not in text


def test_a_copy_and_a_step_may_be_one_statement():
    text = function("    int old;\n\n    old = number++;\n    draw(old, 1);\n")
    assert "    draw(number++, 1);\n" in match_shapes.with_steps(text)[0]


def test_a_choice_may_have_a_long_test():
    text = match_shapes.with_choices(CHOICE.replace("(row < 0xd)", "((row == 1) ||\n        (row == 2))"))[0]
    assert "(row == 2) ? row << 4 :" in text and "int y;" not in text


def test_the_padding_behind_a_hidden_short_goes_with_it():
    text = function("    struct {\n        short old;\n        char pad_1[2];\n        int row;\n    } _f;\n\n    _f.old = ticks;\n    ticks++;\n    use(_f.old, _f.row);\n")
    text = match_shapes.with_steps(text)[0]
    assert "use(ticks++, _f.row);" in text and "pad_1" not in text and "int row;" in text


def test_a_buffer_has_all_the_bytes_that_are_written_to_it():
    text = function("    char text;\n    int row;\n    char unused_1[196];\n\n    text = 0;\n    row = 1;\n    strcpy((int)&text, 7);\n")
    offsets = {"text": -204, "unused_1": -200, "row": -4}
    new = match_shapes.with_buffers(text, offsets)[0]
    assert "    char text[200];\n    int row;\n" in new and "unused_1" not in new
    assert "    text[0] = 0;\n" in new and "strcpy((int)text, 7);" in new
    assert match_shapes.with_buffers(text.replace("&text", "text"), offsets) == []


def test_the_pieces_of_a_rectangle_that_windows_fills_in():
    text = function("    int rect_2;\n    int local_1;\n    int local_4;\n    int local_3;\n\n    GetWindowRect(handle, (int)&rect_2);\n"
                    "    move(local_4 - rect_2, local_3 - local_1);\n")
    text = match_shapes.with_rectangles(text, {"rect_2": -16, "local_1": -12, "local_4": -8, "local_3": -4})[0]
    name = re.search(r"    struct rect (\w+);", text)[1]
    assert "GetWindowRect(handle, (int)&%s);" % name in text and '#include "rect.h"' in text
    assert "move({0}.right - {0}.left, {0}.bottom - {0}.top);".format(name) in text


FALSE_ARRAY = """extern unsigned char text_buffer;
extern int app_instance;

void FUN_00401000(int x)
{
    int local_c[3];

    local_c[1] = 0x84;
    local_c[2] = x;
    LoadStringA(app_instance, 7, &text_buffer, 0xff);
    local_c[0] = (int)&text_buffer;
    draw_text(local_c[0], local_c[1], local_c[2], 0);
}
"""


def test_an_array_that_only_constants_index_was_separate_locals():
    text = match_shapes.with_locals(FALSE_ARRAY)[0]
    first, second = re.search(r"draw_text\(load_text\(7\), (\w+), (\w+), 0\);", text).groups()
    assert "    %s = 0x84;\n    %s = x;\n" % (first, second) in text and "local_c[" not in text and "struct" not in text
    assert bucket(first) >= bucket(second)      # the lower slot


@pytest.mark.parametrize("use", ["fill(local_c);", "local_c[x] = 1;", "fill(&local_c[1]);"])
def test_an_array_that_is_used_as_one_stays(use):
    assert match_shapes.with_locals(FALSE_ARRAY.replace("    LoadStringA", "    " + use + "\n    LoadStringA")) == []


def test_an_index_that_is_looked_up_for_one_step_is_looked_up_in_it():
    text = function("    int manager;\n\n    if (rand()) {\n        manager = find_manager(team);\n        (managers[manager].morale)--;\n    }\n")
    assert "        (managers[find_manager(team)].morale)--;\n" in match_shapes.with_calls(text)[0]
    assert match_shapes.with_calls(text.replace("    }\n", "        use(manager);\n    }\n")) == []


def test_a_local_that_is_only_set_inside_a_test_goes():
    text = function("    int busy;\n\n    if ((busy = mode == 2 ? 1 : 0) != 0) {\n        use(1);\n    }\n")
    assert "if ((mode == 2 ? 1 : 0) != 0) {" in match_shapes.with_calls(text)[0]


@pytest.mark.parametrize("event", [
    "    if (ui_mode == 0xa) {\n        if (panel_event == 3) {\n            moved = 1;\n        }\n        else {\n            moved = 0;\n        }\n    }\n"
    "    else {\n        if (page_event == 3) {\n            moved = 1;\n        }\n        else {\n            moved = 0;\n        }\n    }\n",
    "    if (ui_mode == '\\n') {\n        moved = panel_event == 3;\n    }\n    else if (page_event == 3) {\n        moved = 1;\n    }\n    else {\n        moved = 0;\n    }\n"])
def test_the_event_of_the_panel_or_the_page_behind_it(event):
    text = match_shapes.with_events(function("    int moved;\n\n" + event + "    if (moved) {\n        use(1);\n    }\n"))
    assert "    moved = event_is(3);\n    if (moved) {" in text and '#include "control.h"' in text
    assert "    if (event_is(3)) {" in match_shapes.with_choices(text)[0]


def test_an_event_or_flag_written_out_in_a_test():
    text = function("    if (!(ui_mode == 0xa ? panel_event == 3 : page_event == 3) || (ui_mode == 0xa ? panel_flags & 4 : page_flags & 4)) {\n        use(1);\n    }\n")
    assert "if (!event_is(3) || flag_is_set(4)) {" in match_shapes.with_events(text)
    different = text.replace("page_event == 3", "page_event == 4")
    assert "panel_event == 3" in match_shapes.with_events(different)


DOUBLES = """extern double cos();

void FUN_00401000(int angle)
{
    char local_8[4];
    int local_4;
    char local_10[4];
    int local_c;

    *(double *)local_8 = (double)angle / 360.0;
    *(double *)local_8 = cos(*(int *)local_8, local_4);
    if (*(double *)local_8 <= 2.0) {
        *(int *)local_8 = 0;
        local_4 = -0x40100000;
    }
    local_c = local_4;
    *(int *)local_10 = *(int *)local_8;
    use((int)*(double *)local_10);
}
"""


def test_two_words_that_are_read_as_a_double_are_one_double():
    text = match_shapes.with_doubles(DOUBLES, {"local_8": -8, "local_4": -4, "local_10": -16, "local_c": -12})[0]
    assert "    double local_8;\n    double local_10;\n" in text
    assert "local_8 = cos(local_8);" in text and "        local_8 = -1.0;\n    }\n    local_10 = local_8;\n" in text
    assert "use((int)local_10);" in text and "local_4" not in text and "local_c" not in text


def test_a_double_whose_upper_word_has_a_use_of_its_own_stays():
    offsets = {"local_8": -8, "local_4": -4, "local_10": -16, "local_c": -12}
    assert match_shapes.with_doubles(DOUBLES.replace("use((int)", "use(local_4 + (int)"), offsets) == []


def test_only_the_locals_below_every_other_one_can_be_hidden():
    text = function("    int a;\n    int b;\n    int real;\n\n    real = 1;\n    a = n;\n    n++;\n    use(a);\n    b = m;\n    m++;\n    use(b, real);\n")
    versions, blocker = match_shapes.hidden_only(match_shapes.with_steps, text, {"b": -12, "real": -8, "a": -4})
    assert blocker == "real" and "use(m++, real);" in versions[0] and "use(a);" in versions[0]
    versions, blocker = match_shapes.hidden_only(match_shapes.with_steps, text, {"b": -12, "a": -8, "real": -4})
    assert blocker is None and "use(n++);" in versions[0]


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_no_buffer_is_declared_as_its_first_element():
    paths = [path for path in match.source_files() if re.search(r"char (?:unused_|pad_)\w+\[", path.read_text(encoding="utf-8"))]
    offsets = match_shapes.frames(paths)
    short = {path.stem: [first.name for first, _ in match_shapes.short_buffers(path.read_text(encoding="utf-8"), offsets.get(path, {}))] for path in paths}
    assert {name: found for name, found in short.items() if found} == {}


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_an_initialised_table_compiles_to_the_oracle_bytes():
    """walking_figure_step holds a table of 24 pictures that nothing reads."""
    text = (match.SRC / "fn_0047e0e0.c").read_text(encoding="utf-8")
    assert "[24] = {0, 1, 2, 3, 4, 7, 5, 6," in text and "local_" not in text
    assert (match.SRC / "fn_0047e0e0.c") in match.Session().exact_sources([match.SRC / "fn_0047e0e0.c"])


@pytest.mark.skipif(not match.SRC.is_dir(), reason="no matched sources")
def test_no_column_of_a_table_is_an_array_of_its_own():
    """char a[1], b[1], c[157] with the index n * 4 is one table of records, and one local that n runs past is part of it."""
    width = {"char": 1, "short": 2, "int": 4}
    found = []
    for path in match.source_files():
        function = match_variables.Function(path.read_text(encoding="utf-8"))
        for name, declaration in function.locals + [member for members in function.fields.values() for member in members]:
            shape = re.fullmatch(r"(?:unsigned )?(char|short|int)\s*((?:\[(?:0x[0-9a-f]+|\d+)\])+)", declaration.strip())
            if not shape:
                continue
            size = width[shape[1]]
            for count in re.findall(r"\w+", shape[2]):
                size *= int(count, 0)
            if size <= 4 and re.search(r"\b%s(?:\[| \+ )(?!0x)[a-z_]" % name, function.body):
                found.append((path.stem, re.sub(r"_\d+$", "", name)))   # a number may keep the stack slot
    # The original marks a car in this array of four and asks for a team, so it goes past the end by itself.
    assert found == [("fn_0048b350", "stop_was_sent")]
