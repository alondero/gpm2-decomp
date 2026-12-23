"""Tests for tools/match_excerpt.py: the best order of the declarations, judged on the statements that depend on it."""
import shutil

import pytest

from tools import match, match_excerpt, match_order, match_read

oracle = pytest.mark.skipif(not match.ORACLE.is_file() or match.find_compiler(match.load_config())[0] != "original",
                            reason="oracle executable or original compiler not present")


def test_every_statement_gets_a_line_of_its_own():
    text = "void f(int team)\n{\n    int i;\n\n    i =\n        g(team,\n        \"(\");\n    i++;\n}\n"
    assert match_excerpt.one_line_each(text).endswith("\n\n    i = g(team, \"(\");\n    i++;\n}\n")


@pytest.mark.parametrize("line, alone", [
    ("    if (a < b) {", "if (a < b) { }"), ("    } else if (a < b) {", "if (a < b) { }"), ("    else if (a < b) {", "if (a < b) { }"),
    ("    for (i = 0; i < n; i++) {", "for (i = 0; i < n; i++) { }"), ("    } while (a < b);", "do { } while (a < b);"),
    ("    x = a + b;", "x = a + b;"), ("    return a + b;", "return a + b;"),
    ("    break;", None), ("    goto end;", None), ("    return;", None), ("    else {", None), ("    }", None), ("    case 3:", None)])
def test_a_statement_can_stand_alone(line, alone):
    assert match_excerpt.statement(line) == alone


def test_marks_go_on_operands_and_never_on_what_is_assigned():
    lines = match_excerpt.marked("    x = rows[i].y + b;")
    assert "    x = rows[(&i)[0]].y + b;" in lines and "    x = rows[i].y + (b + 0);" in lines and "    x = (&rows[i].y)[0] + b;" in lines
    assert all(line.startswith("    x = ") for line in lines)
    assert "    if (b > a) {" in match_excerpt.marked("    if (a < b) {")
    assert all('"a b"' in line for line in match_excerpt.marked('    f("a b", a);'))


@pytest.fixture
def folder():
    yield "test-excerpt"
    for name in ("test-excerpt", "obj-test-excerpt"):
        shutil.rmtree(match.OUT / name, ignore_errors=True)


@oracle
def test_the_excerpt_agrees_with_the_whole_function(folder):
    """race_step is 36 KB of code; the excerpt holds the few statements that react to the order of its declarations."""
    path = match.find_source(0x48b350)
    exact = match_excerpt.one_line_each(path.read_text(encoding="utf-8"))
    excerpt = match_excerpt.Excerpt(match.Session(), path.stem, exact, exact, folder, samples=8)
    assert 5 < len(excerpt.places) < 80 and len(excerpt.small) < len(exact) / 3
    layout = match_order.Layout(excerpt.small)
    turned = layout.start()[:2] + (tuple(sorted(layout.start()[2])),)
    good, bad = excerpt.judge([excerpt.small, layout.write(turned)])
    assert good == 0 and bad > 0


def test_the_lowest_named_local_ends_the_slots_that_the_compiler_made():
    """race_step keeps the old value of this_swap++ in such a slot, and its place depends on the whole function."""
    text = "void f()\n{\n    struct {\n        int x;\n        short y;\n    } rows[3];\n    int i;\n\n    i = 0;\n}\n"
    assert match_excerpt.lowest_local(text) == -(3 * 6 + 2 + 4)     # six bytes a row, packed to two; every local ends on a word


@oracle
def test_a_statement_that_no_order_gives_gets_its_mark_back(folder):
    """player_team is a widened short, so the compiler loads it before any plain index (show_insurance_page)."""
    path = match.find_source(0x472180)
    text = path.read_text(encoding="utf-8")
    plain = match_read.without_marks(text)
    assert plain != text
    found = match_excerpt.with_marks(match.Session(), path.stem, plain, folder)
    assert found is not None and match_order.noise(found)[0] == match_order.noise(text)[0]
