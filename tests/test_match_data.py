"""The starting values in src/data/ and the tool that compares them with the oracle."""
from pathlib import Path

import pytest

from tools import match, match_data, relink

ROOT = Path(__file__).resolve().parents[1]
pytestmark = pytest.mark.skipif(not match.ORACLE.is_file() or match.find_compiler(match.load_config())[0] != "original",
                                reason="oracle or original compiler missing")


@pytest.fixture(scope="module")
def session():
    return match.Session()


def problems_of(session, text, name):
    """Compile one text as a data file and return what the check says about it."""
    folder = ROOT / "build" / "data-tests"
    folder.mkdir(parents=True, exist_ok=True)
    path = folder / (name + ".c")
    path.write_text(text, encoding="ascii")
    return match_data.definitions(session, [path])[1]


def test_every_definition_is_exact(session):
    found, problems = match_data.definitions(session)
    assert problems == []
    assert len([item for item in found if not item.name.startswith("$SG")]) >= 231


@pytest.mark.parametrize("name, text, says", [
    ("right", "int chat_targets = 15;", None),
    ("wrong_number", "int chat_targets = 14;", "0e000000, the oracle has 0f000000"),
    ("wrong_last_number", "unsigned short repair_times[4] = {450, 350, 150, 251};", "+0x6: fb00"),
    ("wrong_text", 'unsigned char *baton_text = "BATOM";', "'BATOM' is not what the oracle points at"),
    ("short_text", 'unsigned char *baton_text = "BATO";', "'BATO' is not what the oracle points at"),
    ("address_as_number", "int baton_text = 0x71b97c;", "a number where the oracle has an address"),
    ("wrong_function", "extern int transfer_idle(); int (*transfer_progress_call)() = transfer_idle;", "f07b5000, the oracle has b0795000"),
    ("wrong_high_bytes", "int chat_key = 0; ", "00000000, the oracle has 76000000"),
    ("zero_for_a_value_behind", "short DAT_00718764 = 0;", "0000, the oracle has f055"),
    ("zeros_for_a_neighbour", "int dde_timer_id[4] = {0};", "the oracle has 42656e65"),
    ("too_long", "int chat_key[3] = {118, 1, 5};", "05000000, the oracle has 00000000"),
    ("over_another", "int chat_key[2] = {118, 1}; int chat_key_is_on = 1;", "defined over each other"),
    ("no_address", "int nobody_knows_this = 1;", "has no address in names.tsv"),
    ("no_value", "int dde_timer_id;", "has no starting value"),
    ("static", "static int lost = 7;", "its address is unknown"),
    ("artwork", "unsigned char tag_player_picture[4] = {0xe1, 0xe1, 0xe1, 0xe1};", "stays in the original program"),
])
def test_what_the_check_accepts_and_refuses(session, name, text, says):
    problems = problems_of(session, text + "\n", name)
    if says is None:
        assert problems == []
    else:
        assert any(says in problem for problem in problems), problems


def test_every_address_among_the_variables_without_a_value_has_a_definition(session):
    found = match_data.definitions(session, [match_data.DATA / "variables.c"])[0]
    assert len(found) > 1000 and all(item.empty for item in found)
    assert match_data.homeless(found, session.oracle) == []
    without_teams = [item for item in found if item.name != "_teams"]
    assert 0x0069EB30 in match_data.homeless(without_teams, session.oracle)


def test_the_tables_of_teams_and_cars_have_a_fifteenth_row(session):
    """fn_004b1fa0 and its neighbours reach row 14; with 14 rows a port would write over the variables behind them."""
    found = {item.name: item for item in match_data.definitions(session, [match_data.DATA / "variables.c"])[0]}
    assert found["_teams"].va <= 0x006AC066 < found["_teams"].end
    assert found["_chassis"].va <= 0x006B6040 < found["_chassis"].end


def test_every_data_file_says_that_the_licence_does_not_cover_it():
    texts = [path.read_text(encoding="ascii") for path in match_data.source_files()]
    assert texts and all("see README.md in this folder for what the licence covers" in text for text in texts)
    assert "does not cover" in (match_data.DATA / "README.md").read_text(encoding="utf-8")


def test_every_named_variable_with_a_starting_value_is_defined(session):
    """Also those that start at 0: a build without the original needs them all."""
    ranges = [(item.va, item.end) for item in match_data.definitions(session)[0]]
    ranges += [(match.symbol_va(name), match.symbol_va(name) + size) for name, size in match_data.EXTRACTED.items()]
    start = next(item["va"] for item in session.oracle.image.sections if item["name"] == ".data")
    assert [name for name, va in match.ledger_names().items() if start <= va < match_data.RUNTIME_DATA_START
            and not any(low <= va < high for low, high in ranges)] == []
