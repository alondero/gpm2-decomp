"""Tests for tools/match_rows.py: a local that holds the address of a table row becomes a pointer to it."""
import pytest

from tools import match, match_records, match_rows

HEADER = """#pragma pack(push, 1)
struct wheel {
    short wear;             /* +0x00 */
    short heat;             /* +0x02 */
};
struct wagon {
    unsigned char part[4];  /* +0x00 */
    unsigned short aids;    /* +0x04 */
    short gear[3];          /* +0x06 */
    int faults;             /* +0x0c */
    struct wheel wheels[2]; /* +0x10 */
    char mood;              /* +0x18 */
};
#pragma pack(pop)
extern struct wagon wagons[4][2];
"""


@pytest.fixture
def headers(tmp_path, monkeypatch):
    (tmp_path / "wagon.h").write_text(HEADER, encoding="utf-8")
    (tmp_path / "names.tsv").write_text("wagons\t0x00600000\tx\n", encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)
    return match_records.Headers()


def source(declaration, *statements):
    return '#include "wagon.h"\n\nint f(int team, int seat, int i)\n{\n    int x;\n    %s\n\n%s    return x;\n}\n' % (
        declaration, "".join("    %s\n" % statement for statement in statements))


def pointed(headers, declaration, *statements):
    """The declaration and the statements of the boldest version."""
    versions = match_rows.versions(headers, source(declaration, *statements))
    if not versions:
        return None
    lines = [line.strip() for line in versions[0].split("\n")]
    start = lines.index("int x;") + 1
    return [line for line in lines[start:lines.index("return x;")] if line]


ROW = "row = (int)(wagons[team][seat].part);"


@pytest.mark.parametrize("read, member", [
    ("x = *(unsigned char *)(row);", "x = row->part[0];"),
    ("x = *(unsigned char *)(row + 2);", "x = row->part[2];"),
    ("x = *(unsigned short *)(row + 0x4) & 1;", "x = row->aids & 1;"),
    ("x = *(short *)(row + i * 2 + 6);", "x = row->gear[i];"),
    ("x = *(short *)((row + 0) + 8);", "x = row->gear[1];"),
    ("*(int *)(row + 0xc) |= 4;", "row->faults |= 4;"),
    ("x = *(short *)(row + i * 4 + 0x12);", "x = row->wheels[i].heat;"),
    ("x = wagons[*(unsigned char *)(row + 1)][0].mood;", "x = wagons[row->part[1]][0].mood;"),
])
def test_a_read_through_the_address_of_a_row_is_a_member(headers, read, member):
    assert pointed(headers, "int row;", ROW, read) == ["struct wagon *row;", "row = &wagons[team][seat];", member]


def test_a_pointer_to_characters_counts_in_its_own_elements(headers):
    assert pointed(headers, "unsigned short *row;", "row = (unsigned short *)(wagons[team][seat].part);", "x = row[2] & 2;") == [
        "struct wagon *row;", "row = &wagons[team][seat];", "x = row->aids & 2;"]


def test_an_address_inside_the_row_is_a_pointer_to_that_member(headers):
    assert pointed(headers, "int gear;", "gear = (int)(&wagons[team][seat].gear[i]);", "*(short *)(gear) = 0;", "(*(short *)(gear))++;") == [
        "short *gear;", "gear = &wagons[team][seat].gear[i];", "*gear = 0;", "(*gear)++;"]
    assert pointed(headers, "int wheel;", "wheel = (int)&wagons[team][seat].wheels[i];", "x = *(short *)(wheel + 2);") == [
        "struct wheel *wheel;", "wheel = &wagons[team][seat].wheels[i];", "x = wheel->heat;"]


def test_a_distance_added_to_the_row_names_the_member_there(headers):
    assert pointed(headers, "int gear;", "gear = (int)(wagons[team][seat].part) + 6;", "x = *(short *)(gear + i * 2);") == [
        "short *gear;", "gear = wagons[team][seat].gear;", "x = gear[i];"]


def test_a_read_of_another_type_keeps_a_cast_in_some_version(headers):
    versions = match_rows.versions(headers, source("int row;", ROW, "x = *(unsigned short *)(row + 6);", "x = *(unsigned char *)(row + 4);"))
    assert "x = row->gear[0];" in versions[0]
    assert any("x = (unsigned short)row->gear[0];" in text and "x = (unsigned char)row->aids;" in text for text in versions)
    assert any("x = *(unsigned short *)&row->gear[0];" in text and "x = *(unsigned char *)&row->aids;" in text for text in versions)


def test_the_address_may_be_passed_on_or_compared_with_nothing(headers):
    assert pointed(headers, "int row;", ROW, "g(row, 1);", "x = *(short *)(row + 6);")[2] == "g(row, 1);"


@pytest.mark.parametrize("statements", [
    (ROW, "x = row + 1;"),                                      # arithmetic on the address itself
    (ROW, "row = i;", "x = *(short *)(row + 6);"),              # sometimes something else
    (ROW, "row += 5;", "x = *(short *)(row + 6);"),             # not a whole record
    (ROW, "x = *(int *)(row + 5);"),                            # no member there
    ("row = wagons[team][seat].aids;", "x = row + 6;"),         # a value, not an address
    (ROW,),                                                     # nothing read through it
])
def test_anything_else_is_left_alone(headers, statements):
    assert not match_rows.versions(headers, source("int row;", *statements))


def test_every_local_with_an_address_is_offered_together_first(headers):
    text = source("int row;\n    int gear;", ROW, "gear = (int)(&wagons[team][seat].gear[i]);", "x = *(short *)(gear) + *(short *)(row + 6);")
    assert "x = *gear + row->gear[0];" in match_rows.versions(headers, text)[0]


def test_a_step_along_an_array_counts_elements(headers):
    start = "gear = (int)(wagons[team][seat].gear);"
    assert pointed(headers, "int gear;", start, "x = *(short *)(gear + 2);", "gear += 2;")[1:] == ["gear = wagons[team][seat].gear;", "x = gear[1];", "gear++;"]
    assert pointed(headers, "int gear;", start, "x = *(short *)(gear);", "gear -= 4;", "gear = gear + 4;")[2:] == ["x = *gear;", "gear -= 2;", "gear = gear + 2;"]
    assert pointed(headers, "int row;", ROW, "x = *(short *)(row + 6);", "row += 0x19;")[3] == "row++;"


def test_an_address_may_be_taken_right_after_a_case_label(headers):
    assert pointed(headers, "int row;", "switch (i) {", "case 1:", ROW, "x = *(short *)(row + 6);", "}")[3:5] == ["row = &wagons[team][seat];", "x = row->gear[0];"]


def test_a_store_through_the_pointer_is_not_a_new_address(headers):
    assert pointed(headers, "unsigned char *row;", "row = wagons[team][seat].part;", "*row = 3;", "x = *(short *)(row + 6);")[1:] == [
        "row = &wagons[team][seat];", "row->part[0] = 3;", "x = row->gear[0];"]


def told(headers, text, **types):
    return match_rows.told_versions(headers, text, types)[0]


def test_a_reader_can_say_what_an_address_from_a_call_points_at(headers):
    text = source("int row;", "row = find_wagon(team);", "x = *(short *)(row + 6 + i * 2);", "*(unsigned char *)(row) = 0;")
    new = told(headers, text, row="wagon")
    assert "struct wagon *row;" in new and "row = find_wagon(team);" in new
    assert "x = row->gear[i];" in new and "row->part[0] = 0;" in new


def test_a_reader_can_say_what_a_parameter_points_at(headers):
    text = source("int row;", "x = *(short *)(team + 0x12);", "strcpy(team + 6, x);").replace('#include "wagon.h"\n', "")
    new = told(headers, text, team="wagon")
    assert "int f(struct wagon *team, int seat, int i)" in new and "x = team->wheels[0].heat;" in new
    assert "strcpy(team->gear, x);" in new and new.lstrip().startswith('#include "wagon.h"')


def test_a_cast_to_an_integer_goes_when_the_reader_names_the_type(headers):
    text = source("char *row;", "row = (int)&wagons[team][seat];", "x = *(int *)(row + 0xc);", "row = row + 0x19;")
    new = told(headers, text, row="wagon")
    assert "row = &wagons[team][seat];" in new and "x = row->faults;" in new and "row++;" in new.replace("row = row + 1;", "row++;")


def test_a_type_that_does_not_fit_is_refused(headers):
    text = source("int row;", "row = find_wagon(team);", "x = *(int *)(row + 0x40);")
    assert match_rows.told_versions(headers, text, {"row": "wagon"}) == []
