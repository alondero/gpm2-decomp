"""Tests for tools/match_order.py: an order of the declarations instead of order marks and padding."""
import random
import shutil

import pytest

from tools import match, match_order, match_read
from tools.match_decomp import bucket

compiler = pytest.mark.skipif(match.find_compiler(match.load_config())[0] != "original", reason="original compiler not present")
oracle = pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")

TEXT = '''// MATCH: exact
// Oracle function at virtual address 0x00401000.

#include "team.h"
#include "car.h"

extern int unused_0;
extern int wind;
extern short names[];
extern struct point *place;
extern int rand();

int FUN_00401000(int team, char *text)
{
    int count;
    char name[200];
    struct {
        int a;
    } s;
    int seat;

    count = team;
    return count;
}
'''


def code(*lines):
    """Instructions as match_order.instructions gives them: 'mov eax, dword ptr [a]' names the variable a."""
    found = []
    for line in lines:
        action, _, operands = line.partition(" ")
        name = operands.partition("[")[2].partition("]")[0] if "[" in operands else None
        found.append((action, operands, name))
    return found


def test_a_layout_moves_variables_and_locals_and_keeps_slots():
    layout = match_order.Layout(TEXT)
    start = layout.start()
    assert layout.write(start) == TEXT
    assert layout.names(start) == ["wind", "names", "place", "count", "name", "s", "seat"]
    chooser, state, seen = random.Random(1), start, set()
    for _ in range(60):
        state = match_order.neighbour(state, chooser)
        text = layout.write(state)
        seen.add(text)
        assert sorted(text.splitlines()) == sorted(TEXT.splitlines())
        assert text.index("extern int unused_0;") < text.index("extern int rand();") < text.index("    int count;")
        order = layout.names(state)[3:]
        for one, other in (("count", "name"), ("count", "s"), ("count", "seat"), ("name", "s"), ("name", "seat"), ("s", "seat")):
            assert bucket(one) != bucket(other) or order.index(one) < order.index(other)
    assert len(seen) > 20


def test_functions_without_parameters_may_stand_between_the_variables():
    layout = match_order.Layout(TEXT, functions=True)
    assert layout.names(layout.start())[:4] == ["wind", "names", "place", "rand"]


def test_a_file_with_an_initialised_local_keeps_its_locals_in_place():
    assert match_order.local_declarations(TEXT.replace("int seat;", "int seat = team;"))[0] == []


def test_the_code_says_which_variable_must_be_lower():
    """A comparison loads the lower class first, a sum and a product the higher one."""
    assert match_order.needs(code("mov eax, dword ptr [a]", "cmp dword ptr [b], eax")) == {("a", "b"): 1}
    assert match_order.needs(code("mov ecx, dword ptr [a]", "add ecx, dword ptr [b]")) == {("b", "a"): 1}
    assert match_order.needs(code("mov eax, dword ptr [a]", "imul eax, dword ptr [b]")) == {("b", "a"): 1}
    assert match_order.needs(code("mov eax, dword ptr [a]", "sub eax, dword ptr [b]")) == {}
    assert match_order.needs(code("mov eax, dword ptr [a]", "cmp dword ptr [a], eax")) == {}


def test_widened_values_load_the_other_way_round():
    """min(finishers, length) of a short and an unsigned char: both are computed values."""
    assert match_order.needs(code("movsx eax, word ptr [a]", "xor ecx, ecx", "mov cl, byte ptr [b]", "cmp eax, ecx")) == {("b", "a"): 1}
    assert match_order.needs(code("movsx eax, word ptr [a]", "cmp dword ptr [b], eax")) == {}


def test_classes_come_from_both_directions_of_a_pair():
    first = ("mov eax, dword ptr [a]", "cmp dword ptr [b], eax")
    second = ("mov eax, dword ptr [b]", "cmp dword ptr [a], eax")
    assert match_order.classes(code(*first, *first), ["a", "b"]) == {"a": 0, "b": 1}
    assert match_order.classes(code(*first, *second), ["a", "b"]) == {"a": 0, "b": 0}


def test_a_member_and_a_variable_are_not_settled_by_class():
    assert match_order.plain_variables(TEXT) == {"wind", "place", "team", "text", "count", "seat"}
    pairs = {("wind", "count"): 1, ("names", "count"): 1, ("cars", "names"): 1}
    assert match_order.settled_by_class(pairs, TEXT) == {("wind", "count"): 1, ("cars", "names"): 1}


def test_the_model_finds_an_order_that_the_code_accepts():
    layout = match_order.Layout(TEXT)
    ranks = {"wind": 0, "names": 1, "place": 2, "count": 3, "name": 4, "s": 5, "seat": 6, "team": 1}
    model = match_order.Model(layout, {("place", "team"): 2, ("team", "wind"): 1}, ranks)
    assert model.cost(layout.start()) == 3 and model.least == 0
    order = layout.names(model.settled(layout.start(), random.Random(0)))
    assert order[0] == "place" and order[2] == "wind"


def test_the_model_admits_what_no_order_can_give():
    layout = match_order.Layout(TEXT)
    ranks = {"wind": 1, "names": 1, "place": 1, "count": 2, "name": 2, "s": 2, "seat": 2, "team": 0}
    assert match_order.Model(layout, {("wind", "team"): 1}, ranks).least == 1


def test_a_climb_keeps_the_best_order_and_stops_at_an_exact_one():
    climb = match_order.Climb(match_order.Layout(TEXT))
    texts = climb.propose(6)
    assert texts[0] == TEXT and len(set(texts)) == len(texts) > 3
    climb.learn([9, 4] + [7] * (len(texts) - 2))
    assert climb.cost == climb.best == 4 and climb.layout.write(climb.here) == texts[1]
    again = climb.propose(6)
    assert not set(again) & set(texts)
    climb.learn([5] * (len(again) - 1) + [0])
    assert climb.found == again[-1]


def test_a_file_without_marks_must_lose_padding():
    padded = "".join("extern int unused_%d;\n" % number for number in range(3))
    assert match_order.amounts(padded, 17, False) == [0, 1, 2]
    assert match_order.amounts(padded, 1, False) == [0, 1]
    assert match_order.amounts(padded + "    x = (a + 0) < b;\n", 4, False) == [0, 1, 2, 3, 4]
    assert match_order.amounts(padded, 4, True) == [0, 1, 2, 3, 4]


def test_versions_leave_no_marks_and_no_padding():
    marked = TEXT.replace("    count = team;", "    if ((wind + 0) == team) {\n    }")
    texts = match_order.versions(marked)
    assert any("if (wind == team)" in text for text in texts) and any("if (team == wind)" in text for text in texts)
    assert not any("+ 0" in text or "unused_" in text for text in texts)


@pytest.fixture
def folder():
    yield "test-order"
    for name in ("test-order", "obj-test-order"):
        shutil.rmtree(match.OUT / name, ignore_errors=True)


@compiler
def test_the_compiler_orders_operands_by_the_place_of_the_declaration(folder):
    """A class is an address modulo 1024 in steps of 64 bytes, and every declaration takes 64 bytes."""
    def ranks(prefix, kind):
        names = ["%s%02d" % (prefix, number) for number in range(40)]
        text = "".join("extern %s %s;\n" % (kind, name) for name in names) + "\nvoid FUN_00401000(void)\n{\n}\n"
        data, = match_order.compiled([("fn_00401000", match_order.probe(text, names))], folder, ("/Zi",))
        return list(match_order.classes(match_order.instructions(data), names).values())
    found = ranks("a", "int")
    assert found == ranks("a_much_longer_name_", "short")
    assert max(found) in (15, 16)
    steps = [(after - before) % 16 for before, after in zip(found, found[1:])]
    assert steps.count(1) > 30


@compiler
def test_the_compiler_puts_a_member_second_wherever_it_is_declared(folder):
    """This is how a loose variable that belongs to a structure shows itself, as network.players did."""
    for count in range(17):
        text = ("struct pair { int a; int b; };\n" + "".join("extern int unused_%d;\n" % number for number in range(count))
                + "extern struct pair both;\nvoid FUN_00401000(int one)\n{\n    int two;\n    if (both.b > one) { }\n    if (both.b > two) { }\n}\n")
        data, = match_order.compiled([("fn_00401000", text)], folder, ("/Zi",))
        assert match_order.needs(match_order.instructions(data)) == {("one", "both"): 1, ("two", "both"): 1}


@compiler
def test_the_compiler_loads_a_char_before_a_short_unless_the_short_is_a_member(folder):
    """finisher_count loaded before a char, which only race_finishers.count can do."""
    def first(declaration, use):
        texts = ["".join("extern int unused_%d;\n" % number for number in range(count)) + declaration
                 + "extern unsigned char length;\nvoid FUN_00401000(void)\n{\n    if (%s < length) { }\n}\n" % use for count in range(17)]
        return {next(name for _, _, name in match_order.instructions(data) if name)
                for data in match_order.compiled([("fn_00401000", text) for text in texts], folder, ("/Zi",))}
    assert first("extern short count;\n", "count") == {"length"}
    assert first("struct list { int rows[3]; short count; };\nextern struct list list;\n", "list.count") == {"list"}


@compiler
def test_the_address_of_an_array_inside_a_structure_takes_an_addition(folder):
    """text_field_text is pushed in one instruction, so it is no member of text_field, which ends just before it."""
    def actions(declaration, use):
        text = declaration + "extern int f();\nvoid FUN_00401000(void)\n{\n    f(%s);\n}\n" % use
        data, = match_order.compiled([("fn_00401000", text)], folder, ("/Zi",))
        found = [action for action, _, _ in match_order.instructions(data)]
        return found[:found.index("call")]
    assert "add" not in actions("extern char text[52];\n", "text")
    assert "add" in actions("struct field { int cursor; char text[52]; };\nextern struct field field;\n", "field.text")


@compiler
def test_a_structure_of_four_bytes_comes_back_like_an_integer(folder):
    """point_beside_car, pit_stop_time and wing_error return one; their callers used to unpack an int."""
    head = "struct point { short x; short y; };\nextern int seen;\n"
    body = "void FUN_00401000(void)\n{\n    struct point place;\n    %s\n    seen = place.y;\n}\n"
    texts = [head + "extern struct point f();\n" + body % "place = f();", head + "extern int f();\n" + body % "*(int *)&place = f();"]
    one, other = [match_order.instructions(data) for data in match_order.compiled([("fn_00401000", text) for text in texts], folder, ("/Zi",))]
    assert one == other


@compiler
@oracle
def test_a_scrambled_function_is_solved_again(folder):
    """The declarations of this function decide six operands; it had order marks until they stood in the right places."""
    text = (match.SRC / "fn_004d6ed0.c").read_text(encoding="utf-8")
    layout, chooser, session = match_order.Layout(text), random.Random(2), match.Session()
    state = layout.start()
    for _ in range(30):
        state = match_order.neighbour(state, chooser)
    draft = layout.write(state)
    assert match_order.judge(session, [("fn_004d6ed0", draft)], folder) != [0]
    name, found, cost = match_order.solve("fn_004d6ed0", text, [0], False, 60, 0, folder, draft)
    assert (name, cost) == ("fn_004d6ed0", 0) and match_order.noise(found) == (0, 0)
    assert match_order.judge(session, [("fn_004d6ed0", found)], folder) == [0]


def test_an_array_of_structures_is_a_declaration_like_any_other():
    text = "void f(int team)\n{\n    int i;\n    struct {\n        int x;\n    } rows[4];\n    union {\n        int both;\n        short word[2];\n    } place;\n    int j;\n\n    i = 1;\n}\n"
    assert [name for name, _ in match_order.local_declarations(text)[0]] == ["i", "rows", "place", "j"]
