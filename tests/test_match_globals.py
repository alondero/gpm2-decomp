"""Tests for tools/match_globals.py: global tables declared as what they are."""
import pytest

from tools import match_globals

SOURCE = "extern %s;\nint use();\n\nvoid f(int i)\n{\n    %s\n}\n"


@pytest.mark.parametrize("declared,body,table,indexed", [
    ("char wanted", "use((&wanted)[i], wanted);", "char wanted[]", "use(wanted[i], wanted[0]);"),
    ("char path", "use(*(short *)(&path + i * 2), *(short *)(&path + i * 2 + 4));", "short path[]", "use(path[i], path[i + 2]);"),
    ("char flags[]", "*(unsigned char *)(flags + i) = 0;", "unsigned char flags[]", "flags[i] = 0;"),
    ("char slots[]", "use(*(short *)(slots + i * 10));", "short slots[]", "use(slots[i * 5]);"),
    ("int buffer", "use(*(char *)((int)&buffer + i));", "char buffer[]", "use(buffer[i]);"),
    ("unsigned char names", "use(&names, (&names)[3]);", "unsigned char names[]", "use(names, names[3]);"),
])
def test_a_table_is_declared_and_indexed_as_one(declared, body, table, indexed):
    assert match_globals.proposals(SOURCE % (declared, body))[0] == SOURCE % (table, indexed)


@pytest.mark.parametrize("declared,body", [
    ("char path", "use(*(short *)(&path + i));"),
    ("char path[]", "use(path[i]);"),
    ("int count", "use(count, &count);"),
    ("struct car cars[]", "use(cars[i].x);"),
    ("int framebuffer", "use(*(char *)(framebuffer + i));"),
])
def test_what_is_no_table_of_whole_elements_stays(declared, body):
    assert match_globals.proposals(SOURCE % (declared, body)) == []


def test_text_and_members_stay():
    text = SOURCE % ("char row", 'use("(&row)[i]", (&row)[i], other.row);')
    assert match_globals.proposals(text)[0] == SOURCE % ("char row[]", 'use("(&row)[i]", row[i], other.row);')


def test_the_sign_is_tried_when_stores_hide_it():
    text = SOURCE % ("char flags[]", "*(char *)(flags + i) = 0; *(char *)(flags + 1) = 1; use(*(unsigned char *)(flags + i));")
    assert SOURCE % ("unsigned char flags[]", "flags[i] = 0; flags[1] = 1; use(flags[i]);") in match_globals.proposals(text)


def test_no_table_is_read_through_a_cast_or_one_element():
    assert match_globals.left() == []
