"""Tests for tools/match_pointers.py: an int that holds an address becomes a pointer to the values behind it."""
import pytest

from tools import match_pointers


def source(declaration, *statements, head="int f(int count, int i)", before=""):
    return '%s%s\n{\n    int x;\n    char c;\n    %s\n\n%s    return x;\n}\n' % (
        before + "\n" if before else "", head, declaration, "".join("    %s\n" % statement for statement in statements))


def pointed(text, name, kind, way="plain", sums=False):
    """The lines of the function behind its first two locals, with name as a pointer to kind."""
    new = match_pointers.with_type(text, name, kind, [way] * match_pointers.mismatches(text, name, kind), sums)
    if new is None:
        return None
    lines = [line.strip() for line in new.split("\n")]
    return [line for line in lines[lines.index("char c;") + 1:-2] if line]


@pytest.mark.parametrize("before, after", [
    ("x = *(int *)(data);", "x = *data;"),
    ("*(int *)(data) = i;", "*data = i;"),
    ("x = *(int *)(data + 0xc);", "x = data[3];"),
    ("x = *(int *)(data + i * 4);", "x = data[i];"),
    ("x = *(int *)(data + i * 8 + 4);", "x = data[i * 2 + 1];"),
    ("data += 4;", "data++;"),
    ("data -= 4;", "data--;"),
    ("data += 0x10;", "data += 4;"),
    ("data = data + 8;", "data = data + 2;"),
    ("x = data + 4;", "x = (int)data + 4;"),
    ("return data;", "return (int)data;"),
    ("f(data, 1);", "f(data, 1);"),
    ("x = data;", "x = (int)data;"),
    ("x = data != (int)&i;", "x = data != (int *)&i;"),
    ("if (data == count) x = 1;", "if ((int)data == count) x = 1;"),
    ("if (data == 0) x = 1;", "if (data == 0) x = 1;"),
    ("(*(int *)(data + 8))++;", "data[2]++;"),
])
def test_a_read_through_an_address_of_ints(before, after):
    text = source("int data;", "x = *(int *)(data);", before)
    assert pointed(text, "data", "int")[2] == after


@pytest.mark.parametrize("before, after", [
    ("data = (int)&x;", "data = (unsigned char *)&x;"),
    ("data = count;", "data = (unsigned char *)count;"),
    ("data = load(3);", "data = (unsigned char *)load(3);"),
    ("data = (int)bytes;", "data = bytes;"),
    ("data = 0;", "data = 0;"),
])
def test_a_value_gets_the_cast_that_its_type_needs(before, after):
    text = source("int data;", before, "x = *(unsigned char *)(data);", before="extern unsigned char bytes[];")
    assert pointed(text, "data", "unsigned char")[1] == after


@pytest.mark.parametrize("way, after", [("plain", "c = *data;"), ("value", "c = (char)*data;"), ("address", "c = *(char *)data;")])
def test_a_read_of_another_type_can_keep_a_cast(way, after):
    text = source("int data;", "x = *(int *)(data);", "c = *(char *)(data);")
    assert pointed(text, "data", "int", way)[2] == after


def test_a_store_of_another_width_keeps_its_width():
    text = source("int data;", "x = *(int *)(data);", "*(char *)(data) = c;")
    assert pointed(text, "data", "int")[2] == "*(char *)data = c;"


def test_the_written_order_of_a_sum_can_stay():
    text = source("int data;", "x = *(unsigned char *)(data + 2 + i * 4);")
    assert pointed(text, "data", "unsigned char")[1] == "x = data[i * 4 + 2];"
    assert pointed(text, "data", "unsigned char", sums=True)[1] == "x = *(data + 2 + i * 4);"


def test_a_parameter_becomes_a_pointer():
    text = source("int y;", "x = *(int *)(count);")
    new = match_pointers.with_type(text, "count", "int", [])
    assert "int f(int *count, int i)" in new and "x = *count;" in new


@pytest.mark.parametrize("statement", ["x = *(int *)(data + 2);", "data += 2;", "data++;"])
def test_a_distance_between_two_values_is_refused(statement):
    text = source("int data;", "x = *(int *)(data);", statement)
    assert pointed(text, "data", "int") is None


def test_reads_at_many_fixed_distances_are_a_structure():
    text = source("int data;", *("x = *(int *)(data + %d);" % place for place in (0, 4, 8, 16)))
    assert match_pointers.is_structure(match_pointers.reads(text, "data")[0])
    walked = source("int data;", "x = *(int *)(data + i * 4 + 4);", "x = *(int *)(data + 8);", "x = *(int *)(data + 12);")
    assert not match_pointers.is_structure(match_pointers.reads(walked, "data")[0])


def test_an_index_into_a_table_is_not_an_address():
    text = source("int data;", "x = *(unsigned char *)(data + pixels);", before="extern int pixels;")
    assert match_pointers.holds_an_index(text, "data")
    assert not match_pointers.holds_an_index(source("int data;", "x = *(unsigned char *)(data + i);"), "data")
