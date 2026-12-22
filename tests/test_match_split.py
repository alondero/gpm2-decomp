"""Tests for tools/match_split.py: invented frame structures become ordinary locals in the same stack slots."""
import pytest

from tools import match, match_split
from tools.match_decomp import bucket

FRAME = """void f(int team)
{
#pragma pack(push, 1)
    struct {
        int text;
        char kind;
        char pad_1[3];
        int local_c;
        char name[200];
    } _f;
#pragma pack(pop)

    _f.local_c = team;
    _f.kind = 1;
    if ((_f.local_c + 0) < (&_f.text)[0]) {
        g(_f.name, "_f.text");
    }
}
"""


def slots(names):
    """Names from the first stack slot outwards, given in declaration order (match_variables.rename_locals)."""
    return sorted(names, key=lambda name: (bucket(name), -names.index(name)))


def test_members_become_segments_from_the_top_of_the_frame():
    frame = match_split.read_frame(FRAME)
    assert [part.name for part in frame.slots] == ["name", "local_c", "kind", "text"]


@pytest.mark.parametrize("order", [(0, 1, 2, 3), (3, 2, 1, 0), (2, 0, 3, 1)])
def test_names_keep_every_slot_whatever_the_declaration_order(order):
    frame = match_split.read_frame(FRAME)
    names = match_split.choose_names(frame, order)
    declared = [names[place] for place in order]
    assert slots(declared) == [names[place] for place in range(4)]
    assert names[0] in match_split.options("name") and "team" not in names


def test_the_structure_and_every_use_are_replaced():
    text = match_split.split(FRAME, (3, 2, 1, 0))
    assert "_f." not in text.replace('"_f.text"', "") and "struct" not in text and "pragma" not in text and "pad_1" not in text
    assert '"_f.text"' in text


def test_spellings_that_only_served_the_structure_can_go():
    text = match_split.split(FRAME, (3, 2, 1, 0), plain=True)
    assert "+ 0" not in text and "(&" not in text


@pytest.mark.parametrize("change", [
    ("char pad_1[3];", "char other;\n        short pair;"),   # two members in one word: a real structure or array
    ("_f.kind = 1;", "h(&_f);"),                               # the structure is used as a whole
    ("int text;", "struct { int a; } text;"),
])
def test_frames_that_are_real_structures_are_left_alone(change):
    assert match_split.read_frame(FRAME.replace(*change)) is None


def test_other_locals_keep_their_place_around_the_structure():
    text = FRAME.replace("#pragma pack(pop)\n", "#pragma pack(pop)\n    int pp;\n    int cc;\n")
    names = [part.name for part in match_split.read_frame(text).slots]
    assert sorted(names, key=names.index) == names and set(names) == {"name", "local_c", "kind", "text", "pp", "cc"}
    assert abs(names.index("name") - names.index("text")) == 3


def test_counters_stay_single_letters_and_simple_names_are_tried_first():
    assert match_split.options("i")[:2] == ["i", "j"] and all(len(name) == 1 for name in match_split.options("i"))
    frame = match_split.read_frame(FRAME)
    costs = [match_split.cost(frame, order) for order in match_split.orders(frame, 6)]
    assert costs == sorted(costs)
