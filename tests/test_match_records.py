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
"""


@pytest.fixture
def headers(tmp_path, monkeypatch):
    (tmp_path / "squad.h").write_text(HEADER, encoding="utf-8")
    (tmp_path / "names.tsv").write_text("squads\t0x00600000\tx\nline_up\t0x00700000\tx\n", encoding="utf-8")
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


def test_layout_is_read_from_the_header(headers):
    squad = headers.structures["squad"]
    assert squad.size == 0x24
    assert [(offset, name) for offset, name, _ in squad.members][3:] == [(6, "work"), (12, "deals"), (28, "grid")]


@pytest.mark.parametrize("before, after, declaration", [
    ("x = *(int *)(DAT_00600002 + i * 0x24)", "x = squads[i].cash", "extern char DAT_00600002[];\n"),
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
    ("x = a * *(int *)(DAT_00600002 + (i + 1) * 0x24)", "x = a * squads[i + 1].cash", "extern char DAT_00600002[];\n"),
])
def test_uses_become_members(headers, before, after, declaration):
    assert first(headers, before, declaration) == after


def test_width_that_no_member_has_is_left_alone(headers):
    text = "extern char DAT_00600000[];\nvoid f(int i)\n{\n    x = *(int *)(DAT_00600000 + i * 0x24);\n}\n"
    use, = match_records.Finder(headers, text).uses()
    assert match_records.Rewriter(headers).replacement(text, use) == []


def test_offsets_in_the_project_headers_are_the_real_ones():
    """The +0x comments are what readers rely on, so they must agree with the declared types."""
    headers = match_records.Headers()
    for path in sorted(match.SRC.glob("*.h")):
        text = path.read_text(encoding="utf-8")
        for name, body in re.findall(r"struct (\w+) \{(.*?)\n\};", text, re.S):
            written = [(int(offset, 16), member) for member, offset in
                       re.findall(r"(\w+)(?:\[\w+\])*;\s*/\* \+0x([0-9a-f]+)", body)]
            assert written == [(offset, member) for offset, member, _ in headers.structures[name].members], name
    assert headers.structures["team"].size == 0xE78


def test_padding_line_is_replaced_not_added_twice():
    text = '#pragma pack(pop)\n\nextern struct squad squads[10];\n\n#endif\n'
    once = match_records.with_padding(text, "squad", 2)
    assert "extern int squad_padding_0, squad_padding_1;\n" in once
    assert match_records.with_padding(once, "squad", 1).count("squad_padding_") == 1
    assert match_records.with_padding(once, "squad", 0) == text


def test_padding_is_not_mistaken_for_a_table(tmp_path, monkeypatch):
    (tmp_path / "squad.h").write_text(match_records.with_padding(HEADER + "\n#endif\n", "squad", 3), encoding="utf-8")
    (tmp_path / "names.tsv").write_text("squads\t0x00600000\tx\nline_up\t0x00700000\tx\n", encoding="utf-8")
    monkeypatch.setattr(match, "SRC", tmp_path)
    assert set(match_records.Headers().tables) == {"squads", "line_up"}


def test_reading_the_project_headers_is_quick():
    """Passes read the headers once for each source file, so a slow read costs minutes."""
    started = time.perf_counter()
    match_records.Headers()
    assert time.perf_counter() - started < 0.2
