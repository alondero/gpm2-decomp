"""Tests for tools/match_split.py: invented frame structures become ordinary locals in the same stack slots."""
import re

import pytest

from tools import match, match_split, match_variables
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


def test_a_good_name_is_its_own_best_spelling():
    assert match_split.options("quality")[0] == "quality"
    assert match_split.options("quality_3")[:2] == ["quality_3", "quality"]


def test_the_structure_and_every_use_are_replaced():
    text = match_split.split(FRAME, (3, 2, 1, 0))
    assert "_f." not in text.replace('"_f.text"', "") and "struct" not in text and "pragma" not in text and "pad_1" not in text
    assert '"_f.text"' in text


def test_spellings_that_only_served_the_structure_can_go():
    text = match_split.split(FRAME, (3, 2, 1, 0), plain=True)
    assert "+ 0" not in text and "(&" not in text


@pytest.mark.parametrize("change", [
    ("_f.kind = 1;", "h(&_f);"),                               # the structure is used as a whole
    ("int text;", "struct { int a; } text; HUGE_TYPE other;"),      # a member of unknown size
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


PACKET = """void f(int team)
{
#pragma pack(push, 1)
    struct {
        int i;
        char kind;
        char team;
        short place;
        int value;
        char last;
        char pad_1[3];
        int count;
    } _f;
#pragma pack(pop)

    _f.count = team;
    _f.kind = 1;
    _f.value = _f.i;
    send_packet(0x65, 0, 0xfe, 0, (int)&_f.kind, %s);
}
"""


def test_members_that_share_a_word_stay_together_and_the_rest_go_free():
    frame = match_split.read_frame(PACKET % "4")
    assert [part.name for part in frame.slots] == ["count", "last", "value", "packet", "i"]
    text = match_split.rewrite(frame, (0, 1, 2, 3, 4))
    names = match_split.choose_names(frame, (0, 1, 2, 3, 4))
    assert "    struct {\n        char kind;\n        char team;\n        short place;\n    } %s;\n" % names[3] in text
    assert "&%s.kind, 4)" % names[3] in text and "%s = %s;" % (names[2], names[4]) in text and "_f" not in text


@pytest.mark.parametrize("size, inside", [("8", "int value;"), ("0xc", "char last;"), ("9", "char last;")])
def test_a_packet_keeps_every_byte_that_is_sent(size, inside):
    """send_packet(..., &kind, 8) sends value too, so value must stay behind kind in one structure."""
    frame = match_split.read_frame(PACKET % size)
    packet = next(part for part in frame.slots if part.name == "packet")
    assert inside in packet.declaration


def test_a_length_that_is_not_a_constant_leaves_the_structure_alone():
    assert match_split.read_frame(PACKET % "team") is None


def test_an_address_alone_is_no_reason_to_keep_a_structure():
    assert match_split.read_frame(FRAME.replace('g(_f.name, "_f.text");', "g(&_f.kind);")) is not None


def test_a_value_passed_to_a_counted_call_is_no_address():
    """_lread(_f.kind, &buffer, 50000) reads into buffer; the member is only the file handle."""
    assert match_split.counted("_lread(_f.kind, &buffer, 50000);", "_f", set()) == {}
    assert match_split.counted("_lread(file, _f.text, 16); g(&_f.kind);", "_f", {"text"}) == {"text": 16}
    assert match_split.counted("send_packet(1, (int)&_f.kind, 8);", "_f", set()) == {"kind": 8}


# Slots go by bucket(name), last declared first in one bucket; these three share a bucket only if their names say so.
LOOSE = """void f(int speed)
{
    int %s;
    int %s;
    int %s;

    %s = 0;
    %s = 0x6d;
    %s = speed;
    send_packet(0x33, 0, 0xfe, 0, (int)&%s, 0xc);
}
"""


def loose():
    """LOOSE with names whose slots are neighbours, the first one lowest."""
    names = sorted(("data", "local_9", "local_13"), key=lambda name: -match_split.bucket(name))
    return names, LOOSE % (names[0], names[1], names[2], names[0], names[1], names[2], names[0])


def test_locals_that_one_call_sends_together_are_found():
    names, text = loose()
    assert match_split.overruns(text) == {names[0]: 12}
    assert match_split.overruns(text.replace("0xc", "4")) == {}
    assert match_split.overruns(text.replace("(int)&", "(int)")) == {}


def test_a_length_in_a_variable_is_the_largest_it_is_given():
    names, text = loose()
    text = text.replace("0xc)", "speed)").replace("    send", "    speed = 8;\n    if (i) {\n        speed = 0xc;\n    }\n    send")
    assert match_split.overruns(text) == {names[0]: 12}


def test_locals_that_one_call_sends_together_become_one_structure():
    names, text = loose()
    joined = match_split.joined(text)
    assert joined
    for new in joined:
        packet = match_split.re.search(r"\} (\w+);", new)[1]
        assert "    struct {\n        int %s;\n        int %s;\n        int %s;\n    } %s;\n" % (*names, packet) in new
        assert "%s.%s = 0x6d;" % (packet, names[1]) in new and "&%s.%s, 0xc)" % (packet, names[0]) in new
        assert match_split.overruns(new) == {}


def test_a_structure_copied_through_a_smaller_local_overruns_it():
    names, text = loose()
    head = "struct block_12 { char bytes[12]; };\n"
    copy = "*(struct block_12 *)buffer = *(struct block_12 *)&%s;" % names[0]
    text = head + re.sub(r"(?m)^    send[^;]*;", "    " + copy, text)
    assert copy in text
    assert match_split.overruns(text) == {names[0]: 12}
    assert match_split.overruns(text.replace("block_12", "block_4").replace("[12]", "[4]")) == {}


def test_members_that_a_structure_copy_covers_stay_together():
    text = "struct block_8 { char bytes[8]; };\n" + FRAME.replace("_f.kind = 1;", "_f.kind = 1;\n    *(struct block_8 *)h = *(struct block_8 *)&_f.text;")
    frame = match_split.read_frame(text)
    assert [part.inside for part in frame.slots if part.inside] == [["text", "kind", "pad_1"]]


@pytest.mark.parametrize("call", ["load_file(name, (int)saved.text, %s);", "load_file(name, &saved.text[0], %s);", "memcpy((int)saved.text, there, %s);"])
def test_a_file_read_past_the_end_of_a_structure_overruns_it(call):
    """fn_0040f100.c read 118 bytes into the 88 of its structure; the rest lay in an array called unused_3."""
    text = "void f(int name)\n{\n    struct {\n        char kind;\n        char text[87];\n    } saved;\n    char spare[32];\n\n    %s\n}\n" % call
    assert match_split.overruns(text % "0x76") == {"saved": 119}
    assert match_split.overruns(text % "87") == {}


def test_a_file_read_past_the_end_of_an_array_overruns_it():
    text = "void f(int name)\n{\n    char text[20];\n    char spare[32];\n\n    load_file(name, (int)text, %s);\n}\n"
    assert match_split.overruns(text % "0x18") == {"text": 24}
    assert match_split.overruns(text % "20") == {}


def test_a_question_to_the_other_players_is_six_words():
    """Six functions kept its kind in a local of its own, where it looked like a value that nothing reads."""
    text = "void f()\n{\n    int kind;\n    char header[16];\n\n    kind = 0x4d;\n    start_network_transfer(0xfe, 0, (int)header, answered);\n}\n"
    assert match_split.overruns(text) == {"header": 24}
    assert match_split.overruns(text.replace("header[16]", "header[24]")) == {}


def test_no_function_indexes_past_a_local_that_is_no_array():
    """play_commentary took seven numbers from locals that a loop filled through the address of the first."""
    past = re.compile(r"\(\((?:unsigned )?(?:char|short|int) \*\)&(\w+) \+ [a-z]|\(&(\w+)\)\[[a-z]")
    found = []
    for path in match.source_files():
        function = match_variables.Function(path.read_text(encoding="utf-8"))
        plain = {name for name, declaration in function.locals if "[" not in declaration and "struct" not in declaration}
        found += [(path.name, name[1] or name[2]) for name in past.finditer(function.body) if (name[1] or name[2]) in plain]
    assert found == []


def test_no_function_sends_more_than_the_local_it_names():
    """The bytes agree either way, but the values behind the first local would look like dead code."""
    found = {path.name: match_split.overruns(path.read_text(encoding="utf-8")) for path in match.source_files()}
    assert {name: lengths for name, lengths in found.items() if lengths} == {}


def test_a_structure_that_the_file_declares_has_a_size():
    known = match_split.known_structures("""#pragma pack(push, 2)
struct part_condition {
    int condition;
    unsigned char component;
};
#pragma pack(pop)

struct range {
    int most;
    short least;
    struct part_condition parts[2];
};
""")
    assert known["part_condition"].size == 6 and known["range"].size == 18


NESTED = """void f(int team)
{
#pragma pack(push, 1)
    struct {
        int text;
        struct {
            char kind;
            char place;
            short speed;
            int score;
        } rows[4];
        int count;
    } _f;
#pragma pack(pop)

    _f.count = team;
    _f.rows[_f.count].score = _f.text;
    send_packet(0x65, 0, 0xfe, 0, (int)&_f.rows[0].kind, _f.count * 8);
}
"""


def test_a_structure_inside_the_frame_becomes_one_local():
    """It is also how a reader marks a packet whose length is not a constant."""
    frame = match_split.read_frame(NESTED)
    assert [part.name for part in frame.slots] == ["count", "rows", "text"]
    text = match_split.rewrite(frame, (0, 1, 2))
    count, rows, words = match_split.choose_names(frame, (0, 1, 2))
    assert "            int score;\n        } %s[4];\n" % rows not in text and "        int score;\n    } %s[4];\n" % rows in text
    assert "%s[%s].score = %s;" % (rows, count, words) in text and "_f" not in text and "pragma" not in text


def test_a_structure_inside_the_frame_keeps_its_packing():
    text = NESTED.replace("            short speed;\n", "            short speed;\n            char odd;\n")
    frame = match_split.read_frame(text)
    assert "#pragma pack(push, 1)" in next(part for part in frame.slots if part.name == "rows").declaration


BRUSH = """void f(int team)
{
#pragma pack(push, 1)
    struct {
        int i;
        int style;
        int colour;
        int hatch;
        int count;
    } _f;
#pragma pack(pop)

    _f.style = 1;
    _f.i = _f.count;
    g(CreateBrushIndirect((int)&_f.style));
}
"""


def test_a_structure_that_windows_reads_stays_together():
    frame = match_split.read_frame(BRUSH)
    assert [part.inside for part in frame.slots if part.inside] == [["style", "colour", "hatch"]]
    assert match_split.overruns("void f(int team)\n{\n    int style;\n\n    CreateBrushIndirect((int)&style);\n}\n") == {"style": 12}


def test_the_command_says_how_much_mci_reads():
    call = "void f(int team)\n{\n    int from;\n\n    mciSendCommandA(device, 0x806, 1, (int)&from);\n}\n"
    assert match_split.overruns(call) == {"from": 12}


def test_windows_types_have_a_size():
    text = FRAME.replace("int text;", "PALETTEENTRY colours[256];\n        LONG text;")
    assert [part.name for part in match_split.read_frame(text).slots][-2:] == ["text", "colours"]


@pytest.mark.parametrize("statement", ["*(_copy_12 *)(first) = *(_copy_12 *)g();", "*(_copy_12 *)first = *(_copy_12 *)g();",
                                       "send_fast_packet(0x3b, (int)&first[0], 12, 0);"])
def test_a_copy_through_a_typedef_is_a_copy(statement):
    text = "typedef struct { unsigned char b[12]; } _copy_12;\n\nvoid f(int team)\n{\n    int first[2];\n\n    %s\n}\n" % statement
    assert match_split.overruns(text) == {"first": 12}


def test_the_address_of_a_marked_packet_may_have_any_length():
    text = NESTED.replace("} rows[4];", "} packet;").replace("(int)&_f.rows[0].kind", "(int)&_f.packet").replace("_f.rows[_f.count].", "_f.packet.")
    assert [part.name for part in match_split.read_frame(text).slots] == ["count", "packet", "text"]
