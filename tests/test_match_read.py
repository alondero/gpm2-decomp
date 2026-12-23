"""Tests for tools/match_read.py: rewriting exact C into readable C."""
from pathlib import Path

import pytest

from tools import match, match_read

GHIDRA = r'''// MATCH: exact
// Oracle function at virtual address 0x004c3bb0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef unsigned char undefined;
typedef unsigned int undefined4;
typedef unsigned char byte;
typedef unsigned int uint;
typedef int code();
#define true 1
#define CONCAT11(a, b) ((unsigned short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
#define halt_baddata() 0

extern unsigned char DAT_0069f2a6;
extern int DAT_0069f2b0;
undefined4 FUN_004c3c40(uint param_1);

undefined4 FUN_004c3bb0(int param_1)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0xd; local_8++) {
  if ((byte)(&DAT_0069f2a6)[local_8 * 0xe78] == '\x01') {
  if (param_1)
  return local_8;
  }
  }
  switch(param_1) {
  case 1:
  sprintf(x, "undefined4 true\0", true);
  break;
  }
out:
  ;
}
'''


def test_tidy_removes_the_pseudocode_prologue_and_invented_types():
    text = match_read.tidy(GHIDRA)
    for gone in ("typedef", "CONCAT11", "halt_baddata", "byte)", "uint ", "Starter written", "DAT_0069f2b0", "FUN_004c3c40"):
        assert gone not in text, gone
    assert text.startswith("// MATCH: exact\n// Oracle function at virtual address 0x004c3bb0.\n")
    assert "unsigned int FUN_004c3bb0(int param_1)\n{\n    int local_8;\n" in text


def test_tidy_leaves_strings_alone_and_turns_byte_constants_into_numbers():
    text = match_read.tidy(GHIDRA)
    assert '"undefined4 true\\0", 1)' in text
    assert "* 0xe78] == 1)" in text
    assert match_read.plain_constants(r"a = '\xff'; b = '\0'; c = '\t'; d = 'A'; e = '\n';") == r"a = -1; b = 0; c = 9; d = 'A'; e = '\n';"


def test_tidy_indents_by_nesting():
    text = match_read.tidy(GHIDRA)
    assert "        if ((unsigned char)" in text
    assert "            if (param_1)\n                return local_8;\n        }\n    }\n" in text
    assert "    switch(param_1) {\n    case 1:\n        sprintf(" in text
    assert "\nout:\n    ;\n}" in text


def test_tidy_keeps_declarations_that_only_settle_operand_order():
    source = "// MATCH: exact\n\nextern int unused_1;\nextern int DAT_0069f2b0;\n\nint FUN_004c3bb0(void)\n{\n  return 1;\n}\n"
    assert "unused_1" in match_read.tidy(source) and "DAT_0069f2b0" not in match_read.tidy(source)


def test_subtractions_and_comma_spacing():
    assert match_read.subtractions("a = b + -1; c = b + -d; s = \"x + -1\";") == "a = b - 1; c = b + -d; s = \"x + -1\";"
    assert "f(1, 2, \",x\")" in match_read.tidy("int FUN_004c3bb0(int a,int b)\n{\n  f(1,2,\",x\");\n}\n")


def test_windows_header_stays_when_something_undeclared_is_called():
    source = '#include <windows.h>\n\nint FUN_004c3bb0(int a)\n{\n    return %s(a);\n}\n'
    assert "windows.h" not in match_read.without_windows(source % "FUN_004c3bb0")
    assert match_read.without_windows(source % "GetTickCount") is None
    assert match_read.without_windows((source % "FUN_004c3bb0").replace("int a", "HWND a")) is None


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_settle_keeps_the_first_exact_rewrite_and_rejects_others(tmp_path, monkeypatch):
    source = match.SRC / "fn_004c3bb0.c"
    original = source.read_text(encoding="utf-8")
    copy = tmp_path / source.name
    copy.write_text(original, encoding="utf-8")
    wrong = original.replace("0xd", "0xe") if "0xd" in original else original.replace("13", "14")
    commented = original + "/* same code */\n"
    session = match.Session()
    assert match_read.settle(session, {copy: [wrong, commented]}) == {copy: 1}
    assert copy.read_text(encoding="utf-8") == commented
    assert match_read.settle(session, {copy: [wrong]}) == {copy: None}
    assert copy.read_text(encoding="utf-8") == commented


def test_tidy_has_nothing_to_propose_for_a_tidy_file():
    once = match_read.tidy_proposals(GHIDRA)
    assert any("unused_0" in text for text in once) and "unused_0" not in once[0]
    assert match_read.tidy_proposals(match_read.subtractions(match_read.tidy(GHIDRA))) == []


def test_raw_control_bytes_become_numbers():
    text = "x = '%s';\ny = \"a'%s'b\";\nz = '\\n';\n" % (chr(1), chr(2))
    assert match_read.plain_constants(text) == "x = 1;\ny = \"a'%s'b\";\nz = '\\n';\n" % chr(2)


@pytest.fixture
def ledger(tmp_path, monkeypatch):
    (tmp_path / "names.tsv").write_text(
        "scores\t0x00600000\ta table\nplayer\t0x00700000\ta number\nadd_points\t0x00401000\ta function\n", encoding="utf-8")
    (tmp_path / "score.h").write_text(
        "struct score {\n    int total; /* +0x00 */\n};\nextern struct score scores[4];\n", encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)


def test_rename_uses_the_ledger_for_data_and_functions(ledger):
    text = ("// Oracle function at virtual address 0x00401000.\nextern int DAT_00700000;\n\n"
            "void FUN_00401000(void)\n{\n    DAT_00700000 = 1; // DAT_00700000\n    f(\"DAT_00700000\");\n}\n")
    new = match_read.rename_proposals(text)[0]
    assert "extern int player;" in new and "void add_points(void)" in new
    assert "    player = 1;" in new and 'f("DAT_00700000")' in new


def test_rename_leaves_tables_with_a_declared_layout_to_the_records_pass(ledger):
    assert match_read.rename_proposals("extern char DAT_00600000[];\nint f(void)\n{\n    return DAT_00600000[0];\n}\n") == []


def test_rename_avoids_a_name_the_function_already_uses(ledger):
    assert match_read.rename_proposals("extern int DAT_00700000;\nint f(int player)\n{\n    return DAT_00700000 + player;\n}\n") == []


def test_rename_is_not_stopped_by_a_member_of_the_same_name(ledger):
    text = "extern int DAT_00700000;\nvoid f(struct window *w)\n{\n    w->player = DAT_00700000;\n    windows[1].player = 2;\n}\n"
    assert match_read.rename_proposals(text)[0] == text.replace("DAT_00700000", "player")


def test_rename_covers_the_names_ghidra_gives_strings(ledger):
    text = "extern char s___gps_00700000[];\nvoid f(void)\n{\n    g(s___gps_00700000);\n}\n"
    assert match_read.rename_proposals(text)[0] == text.replace("s___gps_00700000", "player")


def test_rename_covers_the_underscore_spelling_and_leaves_a_clash_of_widths_for_last(ledger):
    text = "extern short _DAT_00700000;\nvoid f(void)\n{\n    _DAT_00700000 = 1;\n}\n"
    assert match_read.rename_proposals(text)[0] == text.replace("_DAT_00700000", "player")
    both = ("extern int DAT_00700000;\nextern short _DAT_00700000;\nvoid f(void)\n{\n    _DAT_00700000 = 1;\n"
            "    DAT_00700000 = 2;\n    add_points_1(DAT_00401000);\n}\n")
    texts = match_read.rename_proposals(both)
    assert texts[0].count("extern") == 1 and "DAT_" not in texts[0]
    assert any("add_points_1(add_points)" in item and "    _DAT_00700000 = 1;" in item for item in texts)


def test_rename_declares_a_function_once_when_the_file_also_uses_its_address_as_data(ledger):
    text = ("extern char DAT_00401000[];\nextern int FUN_00401000();\n\n"
            "int f(void)\n{\n    FUN_00401000();\n    return (int)DAT_00401000;\n}\n")
    assert match_read.rename_proposals(text)[0] == (
        "extern int add_points();\n\nint f(void)\n{\n    add_points();\n    return (int)add_points;\n}\n")


def test_rename_joins_an_address_with_the_name_the_file_already_declares(ledger):
    text = ("extern int player;\nextern int DAT_00700000;\n\n"
            "int f(void)\n{\n    return player + DAT_00700000;\n}\n")
    assert match_read.rename_proposals(text)[0] == (
        "extern int player;\n\nint f(void)\n{\n    return player + player;\n}\n")


def test_padding_can_be_limited_to_named_headers(monkeypatch):
    done = []
    monkeypatch.setattr(match_read, "neutral_padding", lambda session, header: done.append(header))
    monkeypatch.setattr(match, "Session", lambda: None)
    match_read.main(["padding", "team.h"])
    assert done == ["team.h"]


def test_shifts_reach_every_part_of_the_compilers_symbol_block():
    """A block holds about 14.5 declarations, so the shifts must leave no wide gap within one."""
    places = sorted(count % 14.5 for count in match_read.SHIFTS)
    gaps = [after - before for before, after in zip(places, places[1:] + [places[0] + 14.5])]
    assert max(gaps) <= 2


def test_tidy_drops_structures_that_nothing_uses():
    used = "struct block_12 { char bytes[12]; };\n"
    text = ("// head\n\n#pragma pack(push, 1)\ntypedef struct { unsigned char b[148]; } _copy_148;\n#pragma pack(pop)\n"
            "struct block_148 { char bytes[148]; };\n" + used +
            "\nvoid f(int i)\n{\n    *(struct block_12 *)i = *(struct block_12 *)(i + 12);\n}\n")
    result = match_read.tidy(text)
    assert "148" not in result and "pragma" not in result and used in result


def test_gather_keeps_as_many_pieces_as_agree_with_each_other():
    """Pieces that are exact alone can clash; only the clashing one should be lost."""
    def judge(trials):
        return [not {2, 5} <= set(chosen) and 7 not in chosen for _, chosen in trials]
    pieces = {"a": [{1: 0, 2: 0}, {3: 0}, {4: 0, 5: 1, 6: 0}, {8: 0}], "b": [{7: 0}], "c": [{1: 0}, {2: 1}]}
    kept = match_read.gather(pieces, judge)
    assert set(kept["a"]) == {1, 2, 3, 4, 6, 8}
    assert kept["b"] == {}
    assert kept["c"] == {1: 0, 2: 1}


def test_late_headers_go_between_the_declarations_and_the_function():
    text = "// head\n\nextern int a;\nint g(int x);\n\nvoid f(void)\n{\n    a = 1;\n}\n"
    result = match_read.with_late_headers(text, ["team.h"], 2)
    declarations, rest = result.split("extern int unused_0;\nextern int unused_1;\n")
    assert declarations.endswith("int g(int x);\n\n" + match_read.LATE_NOTE)
    assert rest == '#include "team.h"\n\nvoid f(void)\n{\n    a = 1;\n}\n'


def test_marks_are_removed_without_joining_a_call_to_its_argument():
    assert match_read.without_marks("a = (b + 0) + (&c)[0];") == "a = b + c;"
    assert match_read.without_marks("a = ((&b)[0] + 0) > c * 1;") == "a = b > c;"
    assert match_read.without_marks("f((team + 0), g(x + 0));") == "f(team, g(x));"
    assert match_read.without_marks("a = (d | 0) + (&cars[i].lap)[0];") == "a = d + cars[i].lap;"


def test_marks_leave_real_arithmetic_and_strings_alone():
    for text in ("a = b + 0x10;", "a = b * 10;", "a = b + 0.5;", "a = b | 0x4;", 's = "(x + 0)";', "a = (&b)[1];"):
        assert match_read.without_marks(text) == text


def test_mark_proposals_replace_old_padding_and_then_take_marks_one_at_a_time():
    text = "// MATCH: exact\nextern int unused_0;\nextern int a;\n\nint f(int b)\n{\n    return (a + 0) + (&b)[0];\n}\n"
    proposals = match_read.mark_proposals(text)
    assert proposals[0] == "// MATCH: exact\nextern int a;\n\nint f(int b)\n{\n    return a + b;\n}\n"
    assert any("unused_1;" in item and "return a + b;" in item for item in proposals)
    assert any("return a + (&b)[0];" in item for item in proposals)
    assert any("return (a + 0) + b;" in item for item in proposals)
    assert match_read.mark_proposals("int f(int b)\n{\n    return b;\n}\n") == []


def test_a_mark_in_a_comparison_may_mean_that_the_sides_were_the_other_way_round():
    assert match_read.turned("if ((team + 0) == _f.team && a < (b + 0)) {") == "if (_f.team == team && b > a) {"
    assert match_read.turned("for (; ((&players)[0] + 0) > i; i++) {") == "for (; i < players; i++) {"
    assert match_read.turned("a = (b + 0) + c * 2;") == "a = (b + 0) + c * 2;"
    assert match_read.turned("a = 2 + (b + 0) == c;") == "a = 2 + (b + 0) == c;"
    assert match_read.turned("if ((a + 0) == b && (c + 0) == d) {", 1) == "if ((a + 0) == b && d == c) {"


def test_mark_proposals_turn_comparisons_and_undo_double_marks():
    text = "extern int a;\n\nint f(int b)\n{\n    if (((&a)[0] + 0) == b) {\n        return (b + 0) + a;\n    }\n}\n"
    proposals = match_read.mark_proposals(text)
    assert any("if (b == a) {\n        return b + a;" in item for item in proposals)
    assert any("if (b == a) {\n        return (b + 0) + a;" in item for item in proposals)
    assert any("if ((a + 0) == b) {\n        return (b + 0) + a;" in item for item in proposals)


def test_marks_include_a_large_constant_added_and_taken_away():
    assert match_read.without_marks("a = t[(page + 0x40000000 - 0x40000000) * 4];") == "a = t[page * 4];"
    assert match_read.without_marks("a = t[i][page + 4 + 0x40000000 - 0x40000000];") == "a = t[i][page + 4];"
    assert match_read.without_marks("a = b + 0x40000000 - 0x40000001;") == "a = b + 0x40000000 - 0x40000001;"


LOCALS = """extern int unused_0;

void f(int team)
{
    int count;
    char name[200];
    struct {
        int a;
    } s;
    int i, j;
    int seat;

    count = team;
}
"""


def test_declaration_orders_keep_every_stack_slot():
    """Slots go by bucket, and in one bucket by the reverse of the declaration order."""
    names = ["count", "name", "s", "seat"]
    buckets = {name: match_read.bucket(name) for name in names}
    texts = match_read.declaration_orders(LOCALS.replace("    int i, j;\n", ""), 20)
    assert len(texts) > 3 and len(set(texts)) == len(texts)
    for text in texts:
        head = text[text.index("{\n"):text.index("    count = team")]
        found = sorted(names, key=lambda name: head.index({"count": "int count;", "name": "char name[200];",
                                                          "s": "    struct {\n        int a;\n    } s;", "seat": "int seat;"}[name]))
        for one in names:
            for other in names[names.index(one) + 1:]:
                if buckets[one] == buckets[other]:
                    assert found.index(one) < found.index(other)


def test_declaration_orders_leave_a_file_alone_when_a_declaration_is_not_simple():
    assert match_read.declaration_orders(LOCALS, 20) == []
    assert match_read.declaration_orders(LOCALS.replace("int i, j;", "int i = team;"), 20) == []


def test_member_proposals_replace_the_padding_and_try_every_amount(ledger):
    text = ("// Oracle function at virtual address 0x00401000.\nextern int unused_0;\nextern char DAT_00600000[];\n\n"
            "int FUN_00401000(int i)\n{\n    return *(int *)(DAT_00600000 + i * 4);\n}\n")
    texts = match_read.member_proposals(text, match_read.match_records.Headers())
    assert "return scores[i].total;" in texts[0] and "unused_" not in texts[0] and '#include "score.h"' in texts[0]
    assert any("unused_11;" in item for item in texts) and all("scores[i]" in item for item in texts)
    assert match_read.member_proposals(texts[0], match_read.match_records.Headers()) == []


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_settle_takes_the_first_exact_text_of_a_long_list(tmp_path):
    original = (match.SRC / "fn_004c3bb0.c").read_text(encoding="utf-8")
    copy = tmp_path / "fn_004c3bb0.c"
    copy.write_text(original, encoding="utf-8")
    wrong = [original.replace("0xd", "0xe").replace("13", "14") + "/* %d */\n" % number for number in range(6)]
    good = [original + "/* good %d */\n" % number for number in range(3)]
    assert match_read.settle(match.Session(), {copy: wrong + good}) == {copy: 6}
    assert copy.read_text(encoding="utf-8") == good[0]


def test_tidy_trades_unused_globals_for_padding():
    """Declarations that nothing uses only move the compiler's symbols; unused_N says so honestly."""
    text = ("// MATCH: exact\n\nextern int unused_0;\nextern int unused_0;\nextern char DAT_0069eb35[];\nextern int player;\n\n"
            "int f(void)\n{\n    return player;\n}\n")
    texts = match_read.tidy_proposals(text)
    assert texts[0] == "// MATCH: exact\n\nextern int player;\n\nint f(void)\n{\n    return player;\n}\n"
    assert any("unused_11;" in item and "DAT_" not in item for item in texts)


def test_padding_is_traded_for_another_order_of_the_locals():
    text = LOCALS.replace("    int i, j;\n", "").replace("extern int unused_0;\n", "extern int a;\nextern int unused_0;\nextern int unused_1;\n")
    texts = match_read.unpadded_proposals(text)
    assert "unused_" not in texts[0] and "int count;\n    char name[200];" in texts[0]
    assert any("unused_" not in item and "int count;\n    char name[200];" not in item for item in texts)
    assert texts[-1].count("unused_") == 1
    assert match_read.unpadded_proposals(texts[0]) == []


def test_mark_proposals_try_other_orders_of_the_locals():
    text = "extern int a;\n\nint f(void)\n{\n    int count;\n    int seat;\n    int team;\n\n    return (a + 0) + count;\n}\n"
    texts = match_read.mark_proposals(text)
    assert any("return a + count;" in item and "int team;\n    int seat;\n    int count;\n" in item for item in texts)


def test_compound_assignments_replace_a_repeated_target():
    text = "    a[i].b =\n        a[i].b - s.c;\n    x = x & 0xfe;\n    y = y - z + 1;\n    k = k2 + 1;\n    p = p * 2 + 1;\n"
    assert match_read.compounds(text) == (
        "    a[i].b -= s.c;\n    x &= 0xfe;\n    y = y - z + 1;\n    k = k2 + 1;\n    p = p * 2 + 1;\n")


def test_member_versions_include_the_compound_spelling(ledger):
    text = ("// Oracle function at virtual address 0x00401000.\nextern char DAT_00600000[];\n\n"
            "void FUN_00401000(int i, int j)\n{\n    *(int *)(DAT_00600000 + i * 4) = *(int *)(DAT_00600000 + i * 4) - j;\n}\n")
    versions = match_read.member_versions(text, match_read.match_records.Headers())
    assert "scores[i].total = scores[i].total - j;" in versions[0]
    assert any("scores[i].total -= j;" in version for version in versions)


def test_a_cast_of_a_member_to_its_own_type_goes(ledger):
    headers = match_read.match_records.Headers()
    text = "a = (int)scores[i].total + (int)scores[(int)j].total;\nb = (char)scores[i].total;\nc = (int)scores;\nd = (int)p->total;\n"
    assert match_read.without_own_casts(text, headers) == (
        "a = scores[i].total + scores[(int)j].total;\nb = (char)scores[i].total;\nc = (int)scores;\nd = p->total;\n")


def test_the_type_of_a_member_comes_from_its_own_table(tmp_path, monkeypatch):
    (tmp_path / "names.tsv").write_text("dogs\t0x00600000\tx\ncats\t0x00700000\tx\n", encoding="utf-8")
    (tmp_path / "pet.h").write_text("struct dog {\n    char id;\n};\nstruct cat {\n    short id;\n    struct dog foes[3];\n};\n"
                                    "extern struct dog dogs[4];\nextern struct cat cats[4];\n", encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)
    headers = match_read.match_records.Headers()
    text = "a = (char)dogs[i].id + (char)cats[i].id + (short)cats[i].id + (char)cats[t[i]].foes[2].id + (char)x[i].id;\n"
    assert match_read.without_own_casts(text, headers) == (
        "a = dogs[i].id + (char)cats[i].id + cats[i].id + cats[t[i]].foes[2].id + (char)x[i].id;\n")


def test_marks_leave_casts_alone():
    assert match_read.without_marks("a = (b + 0) + width((int)&c, (char)*d);") == "a = b + width((int)&c, (char)*d);"


def test_spellings_give_every_combination_and_make_equal_choices_alike():
    text = "a = @{x||y}@; b = @{x||y}@; c = @{1||2}@;"
    found = match_read.spellings(text)
    assert found[0] == "a = x; b = x; c = 1;"
    assert sorted(found) == ["a = x; b = x; c = 1;", "a = x; b = x; c = 2;", "a = y; b = y; c = 1;", "a = y; b = y; c = 2;"]
    assert match_read.spellings("a << 2 | b >> 1;") == ["a << 2 | b >> 1;"]
    assert len(match_read.spellings(text, 3)) == 3


def test_global_orders_only_move_declarations():
    text = ("#include \"team.h\"\n\nextern int first;\nextern char second[];\nextern short third;\n\n"
            "int f(void)\n{\n    return first;\n}\n")
    orders = match_read.global_orders(text, 10)
    assert orders and text not in orders
    assert all(sorted(order.splitlines()) == sorted(text.splitlines()) for order in orders)
    assert all(order.endswith("int f(void)\n{\n    return first;\n}\n") for order in orders)


def test_settle_proposals_hold_no_unresolved_choice():
    text = "// MATCH: exact\n\nextern int player;\n\nint f(void)\n{\n    return @{player||player + 0}@;\n}\n"
    texts = match_read.settle_proposals(text)
    assert texts and not any("@{" in item for item in texts)
    assert any("return player;" in item for item in texts) and any("return player + 0;" in item for item in texts)


def test_the_sign_of_a_member_can_be_turned_both_ways():
    header = "struct team {\n    int cash;   /* +0x00 */\n    unsigned char wins[4];\n};\n"
    turned, kind = match_read.with_other_sign(header, "cash")
    assert kind == "unsigned int" and "    unsigned int cash;   /* +0x00 */\n" in turned
    turned, kind = match_read.with_other_sign(header, "wins")
    assert kind == "char" and "    char wins[4];\n" in turned
    with pytest.raises(SystemExit):
        match_read.with_other_sign(header, "losses")


def test_only_casts_of_the_member_itself_are_dropped():
    text = "a = (unsigned int)teams[i].cash / 2 + (unsigned int)teams[i].wins + (int)teams[i].cash;"
    assert match_read.without_casts_to(text, "unsigned int", "cash") == (
        "a = teams[i].cash / 2 + (unsigned int)teams[i].wins + (int)teams[i].cash;", 1)


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_nearest_finds_the_exact_spelling_and_names_the_difference_otherwise(tmp_path):
    original = (match.SRC / "fn_004c3bb0.c").read_text(encoding="utf-8")
    assert "0xd" in original
    path = tmp_path / "fn_004c3bb0.c"
    path.write_text(original.replace("0xd", "@{0xe||0xd}@", 1), encoding="utf-8")
    differences, text, _ = match_read.nearest(match.Session(), path)
    assert differences == -1 and "0xd" in text and "@{" not in text
    path.write_text(original.replace("0xd", "0xe", 1), encoding="utf-8")
    differences, _, lines = match_read.nearest(match.Session(), path)
    assert differences >= 0 and lines


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle executable not present")
def test_each_member_is_tried_in_a_folder_of_its_own(monkeypatch):
    """Two members tried at the same time once overwrote each other's files and reported nonsense."""
    folders = []
    monkeypatch.setattr(match_read, "exact_texts", lambda session, work, trials, objects: folders.append((work, objects)) or [True] * len(trials))
    said = []
    for member in ("cash", "wins"):
        match_read.try_sign(None, "team.h", member, log=said.append)
    assert folders[0][0] != folders[1][0] and folders[0][1] != folders[1][1]
    assert "stay exact as int" in said[0]
