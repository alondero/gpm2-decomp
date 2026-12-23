"""The names of the network messages in src/match/message_type.h."""
import re

import pytest

from tools import match, match_variables

DEFINED = re.findall(r"(?m)^#define ((?:SM_)?MSG_\w+) (0x[0-9a-f]+)", (match.SRC / "message_type.h").read_text(encoding="utf-8"))
SENDERS = {"send_packet": 0, "send_fast_packet": 0, "send_file": 2, "send_team_file": 2, "send_numbered_block": 1, "send_saved_game": 0}
ACKNOWLEDGEMENT = 9     # closing_dialog_proc and link_event send it, and nothing acts on it


def test_every_type_has_one_name():
    assert len(DEFINED) > 100
    assert len({name for name, _ in DEFINED}) == len({int(value, 16) for _, value in DEFINED}) == len(DEFINED)


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="needs the original program")
def test_the_names_of_the_developers_are_in_the_program():
    image = match.Oracle().image.data
    original = [name for name, _ in DEFINED if name.startswith("SM_")]
    assert len(original) == 8 and all(name.encode() in image for name in original)


def test_no_message_is_sent_by_number():
    found = []
    for path in match.source_files():
        text = path.read_text(encoding="utf-8")
        for call in re.finditer(r"\b(%s)\s*\(" % "|".join(SENDERS), text):
            arguments = match_variables.split_list(text[call.end():match_variables.closing(text, call.end() - 1) - 1])
            place = SENDERS[call[1]]
            kind = arguments[place].strip() if place < len(arguments) else ""
            if re.fullmatch(r"0x[0-9a-fA-F]+|\d+", kind) and int(kind, 0) != ACKNOWLEDGEMENT:
                found.append((path.name, call[1], kind))
    assert found == []
