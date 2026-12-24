"""Tests for tools/match_records.py: byte arithmetic on tables becomes structure members."""
import re
import time

import pytest

from tools import match, match_records

HEADER = """#pragma pack(push, 1)
struct deal {
    unsigned char person;   /* +0x00 */
    short pay;              /* +0x01 */
    char text[5];           /* +0x03 */
};
struct squad {
    unsigned char control;  /* +0x00 */
    char mood;              /* +0x01 */
    int cash;               /* +0x02 */
    unsigned short work[3]; /* +0x06 */
    struct deal deals[2];   /* +0x0c */
    char grid[4][2];        /* +0x1c */
};
#pragma pack(pop)
extern struct squad squads[10];
extern struct squad *line_up;
extern struct squad reserve;
"""
LEDGER = "squads\t0x00600000\tx\nline_up\t0x00700000\tx\nreserve\t0x00800000\tx\n"


@pytest.fixture
def headers(tmp_path, monkeypatch):
    (tmp_path / "squad.h").write_text(HEADER, encoding="utf-8")
    (tmp_path / "names.tsv").write_text(LEDGER, encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)
    return match_records.Headers()


def first(headers, expression, declarations="extern char DAT_00600000[];\n"):
    """The boldest rewriting of the only table use in an expression."""
    text = declarations + "void f(int i, int j)\n{\n    %s;\n}\n" % expression
    finder = match_records.Finder(headers, text)
    uses = list(finder.uses())
    assert len(uses) == 1, uses
    start, end, new = match_records.Rewriter(headers).replacement(text, uses[0])[0]
    return (text[:start] + new + text[end:]).split("{\n    ")[1].split(";\n}")[0]


def test_a_header_without_pack_is_aligned_like_the_original_build(tmp_path):
    body = "struct shape { char kind; short size; char name[3]; int value; char last; };\n"
    (tmp_path / "one.h").write_text(body, encoding="utf-8")
    (tmp_path / "two.h").write_text("#pragma pack(push, 1)\n" + body.replace("shape", "tight") + "#pragma pack(pop)\n", encoding="utf-8")
    found = match_records.Headers(tmp_path).structures
    assert [offset for offset, _, _ in found["shape"].members] == [0, 2, 4, 8, 12] and found["shape"].size == 14
    assert [offset for offset, _, _ in found["tight"].members] == [0, 1, 3, 6, 10] and found["tight"].size == 11


def test_a_function_pointer_is_a_member_of_four_bytes(tmp_path):
    (tmp_path / "link.h").write_text("#pragma pack(push, 1)\nstruct link {\n    char busy;\n    int (*handler)();\n    int mode;\n};\n", encoding="utf-8")
    link = match_records.Headers(tmp_path).structures["link"]
    assert [(offset, name, kind.size) for offset, name, kind in link.members] == [(0, "busy", 1), (1, "handler", 4), (5, "mode", 4)]


def test_layout_is_read_from_the_header(headers):
    squad = headers.structures["squad"]
    assert squad.size == 0x24
    assert [(offset, name) for offset, name, _ in squad.members][3:] == [(6, "work"), (12, "deals"), (28, "grid")]


@pytest.mark.parametrize("before, after, declaration", [
    ("x = *(int *)(DAT_00600002 + i * 0x24)", "x = squads[i].cash", "extern char DAT_00600002[];\n"),
    ("x = *(unsigned short *)(DAT_00600006 + (j << 1) + i * 0x24)", "x = squads[i].work[j]", "extern char DAT_00600006[];\n"),
    ("x = *(unsigned short *)(DAT_00600006 + (j + 1 << 1) + i * 0x24)", "x = squads[i].work[j + 1]", "extern char DAT_00600006[];\n"),
    ("x = *(unsigned short *)(DAT_00600006 + ((j - 1) << 1) + i * 0x24)", "x = squads[i].work[j - 1]", "extern char DAT_00600006[];\n"),
    ("*(char *)(DAT_00600000 + i * 0x24) = 1", "squads[i].control = 1", "extern char DAT_00600000[];\n"),
    ("x = (unsigned int)(unsigned char)(&DAT_00600000)[i * 0x24]", "x = (unsigned int)squads[i].control", "extern char DAT_00600000;\n"),
    ("--(&DAT_00600001)[i * 0x24]", "--squads[i].mood", "extern char DAT_00600001;\n"),
    ("x = *(unsigned short *)(DAT_00600006 + j * 2 + i * 0x24)", "x = squads[i].work[j]", "extern char DAT_00600006[];\n"),
    ("x = *(unsigned short *)(DAT_00600004 + j * 2 + i * 0x24)", "x = squads[i].work[j - 1]", "extern char DAT_00600004[];\n"),
    ("x = *(short *)(&DAT_0060000d + (j - 1) * 8 + i * 0x24)", "x = squads[i].deals[j - 1].pay", "extern char DAT_0060000d;\n"),
    ("x = *(char *)(DAT_0060001c + i * 0x24 + j * 2 + 1)", "x = squads[i].grid[j][1]", "extern char DAT_0060001c[];\n"),
    ("strcpy((int)(DAT_00600000 + i * 0x24 + 0xf), x)", "strcpy((int)(squads[i].deals[0].text), x)", "extern char DAT_00600000[];\n"),
    ("x = *(int *)(i * 0x24 + DAT_00700000 + 2)", "x = line_up[i].cash", "extern int DAT_00700000;\n"),
    ("x = DAT_00600000[*(short *)(i + 4) * 36]", "x = squads[*(short *)(i + 4)].control", "extern unsigned char DAT_00600000[];\n"),
    ("x = DAT_00600026 + 1", "x = squads[1].cash + 1", "extern int DAT_00600026;\n"),
    ("_DAT_00600002 = 5", "squads[0].cash = 5", "extern int _DAT_00600002;\n"),
    ("x = i & DAT_00800000", "x = i & reserve.control", "extern unsigned char DAT_00800000;\n"),
    ("x = reserve_of(&DAT_00800002)", "x = reserve_of(&reserve.cash)", "extern int DAT_00800002;\n"),
    ("strcpy(x, DAT_00800000 + 0x17)", "strcpy(x, reserve.deals[1].text)", "extern char DAT_00800000[];\n"),
    ("x = a * *(int *)(DAT_00600002 + (i + 1) * 0x24)", "x = a * squads[i + 1].cash", "extern char DAT_00600002[];\n"),
    ("x = DAT_00700000[i * 0x24 + 1]", "x = line_up[i].mood", "extern char *DAT_00700000;\n"),
    ("*(int *)&DAT_00600002[(i - 1) * 36] = 5", "squads[i - 1].cash = 5", "extern char DAT_00600002[];\n"),
    ("*(unsigned char *)&DAT_00600000[i * 9] = 5", "squads[i].control = 5", "extern int DAT_00600000[];\n"),
    ("x = ((unsigned short (*)[18])(DAT_00600006 + j * 2))[i][0]", "x = squads[i].work[j]", "extern char DAT_00600006[];\n"),
    ("x = ((char *)&DAT_0060001c[i * 9])[j * 2]", "x = squads[i].grid[j][0]", "extern int DAT_0060001c[];\n"),
    ("x = *(int *)((char *)DAT_00600002 + i * 36)", "x = squads[i].cash", "extern short DAT_00600002[];\n"),
    ("x = *(unsigned short *)((int)((unsigned int)(int)DAT_00600006 + (i * 0x24)) + j * 2)", "x = squads[i].work[j]",
     "extern char DAT_00600006[];\n"),
    ("x = *(char *)((char *)((int)(&DAT_00600000 + i * 0x24) + 0x1c) + j * 2)", "x = squads[i].grid[j][0]", "extern char DAT_00600000;\n"),
    ("x = *(unsigned short *)(DAT_00600006 + (2 - j) * 2 + i * 0x24)", "x = squads[i].work[2 - j]", "extern char DAT_00600006[];\n"),
    ("x = *(short *)(DAT_0060000d + (j - 4) * 8 + i * 0x24)", "x = squads[i].deals[j - 4].pay", "extern char DAT_0060000d[];\n"),
    ("x = *(int *)(DAT_00600002 + i * 0x48)", "x = squads[i * 2].cash", "extern char DAT_00600002[];\n"),
    ("x = *(char *)DAT_00600000 + 1", "x = squads[0].control + 1", "extern char DAT_00600000[];\n"),
    ("*(char *)DAT_00600000 = 1", "squads[0].control = 1", "extern char DAT_00600000[];\n"),
    ("x = i * *(int *)DAT_00600002", "x = i * squads[0].cash", "extern char DAT_00600002[];\n"),
    ("save(file, (int)DAT_00600000, 0x168)", "save(file, (int)squads, 0x168)", "extern char DAT_00600000[];\n"),
    ("x = (unsigned char)DAT_00600026", "x = (unsigned char)squads[1].cash", "extern unsigned char DAT_00600026;\n"),
])
def test_uses_become_members(headers, before, after, declaration):
    assert first(headers, before, declaration) == after


def test_width_that_no_member_has_is_left_alone(headers):
    text = "extern char DAT_00600000[];\nvoid f(int i)\n{\n    x = *(int *)(DAT_00600000 + i * 0x24);\n}\n"
    use, = match_records.Finder(headers, text).uses()
    assert match_records.Rewriter(headers).replacement(text, use) == []


def test_fixed_address_of_another_width_is_left_alone(headers):
    text = "extern int DAT_00600000;\nvoid f(void)\n{\n    x = DAT_00600000;\n}\n"
    assert match_records.groups(headers, text) == []


def spellings(headers, expression, declarations):
    text = declarations + "void f(int i, int j)\n{\n    %s;\n}\n" % expression
    use, = match_records.Finder(headers, text).uses()
    return [(text[:start] + new + text[end:]).split("{\n    ")[1].split(";\n}")[0]
            for start, end, new in match_records.Rewriter(headers).replacement(text, use)]


def test_a_narrow_read_is_the_low_part_of_a_wider_member(headers):
    """(char)cash and cash & 1 load one byte, so a byte read at the start of an int is that int."""
    declared = "extern unsigned char DAT_00600002[];\n"
    assert spellings(headers, "x = DAT_00600002[i * 0x24]", declared) == [
        "x = squads[i].cash", "x = (unsigned char)squads[i].cash", "x = *(unsigned char *)&squads[i].cash"]
    assert spellings(headers, "DAT_00600002[i * 0x24] = 1", declared) == ["*(unsigned char *)&squads[i].cash = 1"]
    assert spellings(headers, "x = DAT_00600002[i * 0x24 + 1]", declared) == []


def test_a_record_step_is_not_an_index_into_an_array_of_bytes(headers):
    """deals[i - 1].person, not text[i * 8 + 1]: the bytes agree, so only this rule keeps the wrong name out."""
    declared = "extern char DAT_00600004[];\n"
    for text in spellings(headers, "x = *(char *)(DAT_00600004 + i * 0x24 + j * 8)", declared):
        assert "deals[j - 1].person" in text
    assert spellings(headers, "x = *(char *)(DAT_00600010 + i * 0x24 + j * 16)", "extern char DAT_00600010[];\n") == []


def test_an_index_far_into_an_array_of_scalars_is_not_a_guess(headers):
    """text[j + 9] is really a later member, reached with an index that starts high."""
    assert spellings(headers, "x = *(char *)(DAT_00600018 + i * 0x24 + j)", "extern char DAT_00600018[];\n") != []
    assert not any("+ 5]" in text or "+ 6]" in text for text in
                   spellings(headers, "x = *(char *)(DAT_00600022 + i * 0x24 + j)", "extern char DAT_00600022[];\n"))


@pytest.mark.parametrize("use", ["DAT_00700000[i].x", "*(int *)(DAT_00700000 + i)"])
def test_a_pointer_to_an_invented_type_is_not_read(headers, use):
    text = "extern Entry *DAT_00700000;\nvoid f(int i)\n{\n    x = %s;\n}\n" % use
    assert match_records.groups(headers, text) == []


def test_the_last_index_can_be_added_to_the_row(headers):
    """grid[j] + i takes the operands in the other order, which some functions need."""
    texts = spellings(headers, "x = *(char *)(DAT_0060001c + i * 0x24 + j * 2 + k)", "extern char DAT_0060001c[];\n")
    assert texts[0] == "x = squads[i].grid[j][k]" and texts[-1] == "x = *(squads[i].grid[j] + k)"
    assert not any("+ 0)" in text for text in spellings(headers, "x = *(char *)(DAT_0060001c + i * 0x24)", "extern char DAT_0060001c[];\n"))


def test_a_distant_member_is_not_a_guess_when_a_near_one_fits(headers):
    """grid[j][0] is at the address, so deals[j + 2] is not worth proposing."""
    for text in spellings(headers, "x = *(char *)(DAT_0060001c + i * 0x24 + j * 2)", "extern char DAT_0060001c[];\n"):
        assert "grid[j][0]" in text


BLOCK = "struct block_36 { char bytes[36]; };\nextern char DAT_00600000[];\nextern char DAT_00800000[];\n"
COPY = "typedef struct { unsigned char b[36]; } _copy_36;\nextern struct squad squads[10];\n"


@pytest.mark.parametrize("before, after, declaration", [
    ("*(struct block_36 *)DAT_00800000 = *(struct block_36 *)(DAT_00600000 + i * 0x24)", "reserve = squads[i]", BLOCK),
    ("*(struct block_36 *)(DAT_00600000 + i * 0x24) = *(struct block_36 *)_f.local_94", "squads[i] = *(struct squad *)_f.local_94", BLOCK),
    ("*(struct block_36 *)&_f.local_94 = *(struct block_36 *)(DAT_00600000 + j * 0x24)", "*(struct squad *)&_f.local_94 = squads[j]", BLOCK),
    ("*(_copy_36 *)(_f.x) = *(_copy_36 *)((unsigned int *)(&squads[i]))", "*(struct squad *)(_f.x) = squads[i]", COPY),
])
def test_copies_of_whole_records(headers, before, after, declaration):
    text = declaration + "void f(int i, int j)\n{\n    %s;\n}\n" % before
    (start, end, versions), = match_records.groups(headers, text)
    assert (text[:start] + versions[0] + text[end:]).split("{\n    ")[1].split(";\n}")[0] == after


def test_a_copy_of_another_size_is_not_a_record(headers):
    text = BLOCK.replace("36", "32") + "void f(int i)\n{\n    *(struct block_32 *)x = *(struct block_32 *)(y + i);\n}\n"
    assert match_records.groups(headers, text) == []


def test_a_table_without_a_header_can_be_surveyed(headers):
    name = match_records.raw_table(headers, 0x00900000, 8, 4)
    text = "extern char DAT_00900004[];\nvoid f(int i)\n{\n    x = *(short *)(DAT_00900004 + i * 8);\n}\n"
    use, = match_records.Finder(headers, text, [name]).uses()
    assert (use[2], use[4].constant, use[5]) == (name, 4, "short")


def test_offsets_in_the_project_headers_are_the_real_ones():
    """The +0x comments are what readers rely on, so they must agree with the declared types."""
    headers = match_records.Headers()
    for path in sorted(match.SRC.glob("*.h")):
        text = path.read_text(encoding="utf-8")
        for name, body in re.findall(r"struct (\w+) \{(.*?)\n\};", text, re.S):
            written = [(int(offset, 16), member) for member, offset in
                       re.findall(r"(\w+)(?:\[\w+\])*(?:\)\([^()]*\))?;\s*/\* \+0x([0-9a-f]+)", body)]
            assert written == [(offset, member) for offset, member, _ in headers.structures[name].members], name
    assert headers.structures["team"].size == 0xE78


def test_a_function_with_a_calling_convention_is_a_pointer_member(tmp_path):
    (tmp_path / "port.h").write_text("struct port {\n    char a[6];\n    int (__fastcall *write)(struct port *, int);\n"
                                     "    int (*read)();\n    char last;\n};\n", encoding="utf-8")
    members = match_records.Headers(tmp_path).structures["port"].members
    assert [(offset, name) for offset, name, _ in members] == [(0, "a"), (6, "write"), (10, "read"), (14, "last")]


def test_unnamed_members_say_what_the_code_does_with_them():
    """unread_XXX is stored and never used, or goes into another unread_ name; no code touches unknown_XXX by name.

    A member called field_XXX would leave open which of the two it is."""
    headers = "".join(path.read_text(encoding="utf-8") for path in match.SRC.glob("*.h"))
    assert re.findall(r"\bfield_[0-9a-f]{2,3}\b", headers) == []
    wrong = []
    for path in match.source_files():
        for line in path.read_text(encoding="utf-8").splitlines():
            for use in re.finditer(r"(?:\.|->)(unread|unknown)_[0-9a-f]{2,3}\b(?:\[[^]]*\])*\s*(=(?!=)|\+\+)?", line):
                stored = use[2] or line.strip().startswith(("unread_", "fill_memory("))
                if use[1] == "unknown" or not stored:
                    wrong.append((path.name, line.strip()))
    assert wrong == []


def test_an_exact_file_carries_no_note_that_it_is_stuck():
    stale = [path.name for path in match.source_files()
             if re.search(r"^// (STUCK|Best \d)", path.read_text(encoding="utf-8"), re.M)]
    assert stale == []


def test_padding_line_is_replaced_not_added_twice():
    text = '#pragma pack(pop)\n\nextern struct squad squads[10];\n\n#endif\n'
    once = match_records.with_padding(text, "squad", 2)
    assert "extern int squad_padding_0, squad_padding_1;\n" in once
    assert match_records.with_padding(once, "squad", 1).count("squad_padding_") == 1
    assert match_records.with_padding(once, "squad", 0) == text


def test_padding_is_not_mistaken_for_a_table(tmp_path, monkeypatch):
    (tmp_path / "squad.h").write_text(match_records.with_padding(HEADER + "\n#endif\n", "squad", 3), encoding="utf-8")
    (tmp_path / "names.tsv").write_text(LEDGER, encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)
    assert set(match_records.Headers().tables) == {"squads", "line_up", "reserve"}


def test_reading_the_project_headers_is_quick():
    """Passes read the headers once for each source file, so a slow read costs minutes. The other tests that run at the
    same time can hold up any one reading, so the quickest of five counts."""
    taken = []
    for _ in range(5):
        started = time.perf_counter()
        match_records.Headers()
        taken.append(time.perf_counter() - started)
    assert min(taken) < 0.2


def test_a_name_that_became_a_table_gives_up_its_plain_declaration(headers):
    """names.tsv may name an address long before a header describes the table there."""
    text = "extern char squads[];\nextern char other[];\nvoid f(int i)\n{\n    x = *(int *)(squads + i * 0x24 + 2);\n    g(\"squads\");\n}\n"
    released = match_records.release_tables(headers, text)
    assert released == text.replace("char squads[]", "char DAT_00600000[]").replace("(squads +", "(DAT_00600000 +")
    (start, end, versions), = match_records.groups(headers, released)
    assert versions[0] == "squads[i].cash"


def test_a_file_that_uses_the_header_keeps_the_table_name(headers):
    text = '#include "squad.h"\nvoid f(int i)\n{\n    x = squads[i].cash;\n}\n'
    assert match_records.release_tables(headers, text) == text


def test_no_table_reaches_over_another_named_global():
    """The bytes prove offsets, not lengths, so a table with a row too many shows only against its neighbours."""
    tables = match_records.Headers().tables
    named = {va: name for name, va in match.ledger_names().items()}
    blocks = {name: (va, va + kind.size) for name, (va, kind) in tables.items() if kind.kind != "pointer"}
    inside = [(name, named[va]) for name, (start, end) in blocks.items() for va in named if start < va < end]
    assert inside == []


def test_the_original_build_packed_structures_to_two_bytes():
    """45 integers of the game's tables lie at 4n + 2, and no short or int at an odd place: that is /Zp2."""
    assert "/Zp%d" % match_records.PACKING in match.load_config()["original"]["flags"]
    structures, halfway, odd = match_records.Headers().structures, [], []

    for name, kind in structures.items():
        for offset, member, inside in kind.members:
            element = inside.of if inside.kind == "array" else inside
            size = element.size if element.kind in ("scalar", "pointer") else 0
            halfway += [(name, member)] * (size == 4 and offset % 4 == 2)
            odd += [(name, member)] * (size > 1 and offset % 2)
    assert len(halfway) >= 45 and odd == []


def test_no_source_packs_its_structures_by_hand():
    texts = {path.name: path.read_text(encoding="utf-8") for path in list(match.source_files()) + sorted(match.SRC.glob("*.h"))}
    assert [name for name, text in texts.items() if "#pragma pack" in text] == []


def test_no_header_names_a_padding_byte():
    """A char at an odd place in front of a wider member is padding."""
    found = []
    for name, kind in match_records.Headers().structures.items():
        for (offset, member, inside), (_, _, following) in zip(kind.members, kind.members[1:]):
            wide = following.of if following.kind == "array" else following
            if member.startswith("unknown") and inside.size == 1 and offset % 2 and wide.kind != "struct" and wide.size > 1:
                found.append((name, member))
    assert found == []
