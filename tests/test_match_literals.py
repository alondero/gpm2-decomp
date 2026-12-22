"""Tests for tools/match_literals.py: string literals that Ghidra took for variables."""
import pytest

from tools import match, match_literals

pytestmark = pytest.mark.skipif(not match.ORACLE.exists(), reason="needs the oracle")


@pytest.fixture(scope="module")
def literals():
    return match_literals.Literals(match.Oracle())


def test_labels_and_formats_are_literals(literals):
    assert literals.text(0x717BE8) == b""
    assert literals.text(0x717C0C) == b"%d"
    assert literals.text(0x715280) == b"GPM_PATHS"


def test_the_last_literal_before_an_aligned_boundary_counts(literals):
    assert literals.text(0x7152C8) == b""
    assert literals.text(0x716308) == b"dumgame.pcx"


def test_a_literal_stored_straight_into_a_local_counts(literals):
    assert literals.text(0x7193E8) == b"mix.wav"
    assert literals.text(0x719478) == b"waveaudio"


@pytest.mark.parametrize("address, why", [
    (0x715070, "its value is read, not its address"),
    (0x715060, "several functions use it"),
    (0x7175B8, "a colour array of 19 words that starts with zeros"),
    (0x71C8C8, "a buffer length whose first byte is not text"),
    (0x71CC78, "a table of pointers"),
    (0x53E000, "uninitialised data"),
])
def test_variables_are_not_literals(literals, address, why):
    assert literals.text(address) is None, why


@pytest.mark.parametrize("text, spelling", [
    (b"", '""'),
    (b'a"b\\c', '"a\\"b\\\\c"'),
    (b"end\r\n\t", '"end\\r\\n\\t"'),
    (b"what??!", '"what?\\?!"'),
    (b"???", '"???"'),
])
def test_quoted(text, spelling):
    assert match_literals.quoted(text) == spelling


class Fake:
    def __init__(self, **known):
        self.known = {int(name[1:], 16): text for name, text in known.items()}

    def text(self, va):
        return self.known.get(va)


SOURCE = """extern char DAT_00717be8;
extern char s_a_b_00717bec[];
extern int DAT_00717bf0;
extern int unused_0;
extern int unused_1;

void FUN_00401000(void)
{
    add_control(2, &DAT_00717be8, 1);
    strcat(text, (int)s_a_b_00717bec);
    draw((int)"kept", DAT_00717bf0);
}
"""


def test_literals_replace_symbols_casts_and_declarations():
    first = match_literals.proposals(SOURCE, Fake(x717be8=b"", x717bec=b"a b"))[0]
    assert 'add_control(2, "", 1);' in first
    assert 'strcat(text, "a b");' in first
    assert 'draw("kept", DAT_00717bf0);' in first
    assert "00717be8" not in first and "00717bec" not in first
    assert "extern int DAT_00717bf0;" in first


def test_padding_declarations_are_tried_again_from_none():
    texts = match_literals.proposals(SOURCE, Fake(x717be8=b"", x717bec=b"a b"))
    counts = {text.count("extern int unused_") for text in texts}
    assert texts[0].count("extern int unused_") == 0
    assert {0, 1, 2, 3} <= counts
    assert len(texts) == len(set(texts))


def test_nothing_to_do_gives_no_proposal():
    text = SOURCE.replace('(int)"kept"', '"kept"')
    assert match_literals.proposals(text, Fake()) == []
