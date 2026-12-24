"""The names of the numbers that race code passes around: car states, race actions, questions and pages."""
import re

import pytest

from tools import match, match_variables

NUMBER = r"(?:0x[0-9a-fA-F]+|\d+)\b"
GROUPS = {"car.h": ("CAR_", "STATUS_"), "race_action.h": ("ACTION_",), "question.h": ("QUESTION_",), "message_type.h": ("PAGE_",)}


def defined(header, prefix):
    text = (match.SRC / header).read_text(encoding="utf-8")
    return {name: int(value, 0) for name, value in re.findall(r"(?m)^#define (%s\w+) (%s)" % (prefix, NUMBER), text)}


def sources():
    for path in match.source_files():
        text = path.read_text(encoding="utf-8")
        yield path.name, text, match_variables.code_only(text)


def arguments(code, function):
    """The arguments of every call of function, leaving its declarations out."""
    for call in re.finditer(r"(?m)^[ \t]+(?:.*[^\w])?(%s)\s*\(" % function, code):
        yield match_variables.split_list(code[call.end():match_variables.closing(code, call.end() - 1) - 1])


@pytest.mark.parametrize("header,prefix", [(header, prefix) for header, prefixes in GROUPS.items() for prefix in prefixes])
def test_every_number_has_one_name(header, prefix):
    names = defined(header, prefix)
    assert len(names) > 5
    assert len(set(names.values())) == len(names)


def test_no_car_state_or_status_is_a_number():
    use = re.compile(r"(?:\.|->)(?:state|status)\s*(?:==|!=|<=|>=|<|>|=)\s*(?:\(\w+\)\s*)?(%s)" % NUMBER)
    raised = re.compile(r"(?:\.|->)status = [^;]*\+ %s;|(?:==|!=) session_type \+ %s" % (NUMBER, NUMBER))
    found = []
    for name, _, code in sources():
        if "cars[" in code or "struct car" in code:
            found += [(name, use_[0]) for use_ in use.finditer(code) if int(use_[1], 0) != 0]
            found += [(name, sum_[0]) for sum_ in raised.finditer(code)]
        for switch in re.finditer(r"switch \(cars\[.*\]\.(?:state|status)\) \{", code):
            body = code[switch.end():match_variables.closing(code, switch.end() - 1)]
            found += [(name, label) for label in re.findall(r"case %s:" % NUMBER, body)]
    assert found == []


def test_no_race_action_is_a_number():
    found = []
    for name, _, code in sources():
        for function in ("send_race_action", "send_car_action"):
            for given in arguments(code, function):
                if not re.search(r"\bACTION_\w+", given[2]) and given[2] != "action":
                    found.append((name, function, given[2]))
        if "run_race_action(int *" in code or "send_car_action(int to_one" in code:
            found += [(name, label) for label in re.findall(r"case %s:|\baction\w* (?:==|>=|<) %s" % (NUMBER, NUMBER), code)]
    assert found == []


def test_no_question_is_asked_by_number():
    found = []
    for name, _, code in sources():
        asked = re.findall(r"struct network_(?:question|transfer) \*?(\w+)", code) + ["arriving_transfer", "outgoing_transfer"]
        holders = "|".join(sorted(set(asked)))
        found += [(name, use[0]) for use in re.finditer(r"\b(?:%s)(?:\.|->)(?:question\.)?kind\s*(?:==|!=|=)\s*%s" % (holders, NUMBER), code)]
        for switch in re.finditer(r"switch \((?:question->kind|file_kind|question_kind|message)\) \{", code):
            if name in ("fn_00502670.c", "fn_00502a10.c", "fn_00502f90.c", "fn_00503030.c", "fn_00535870.c"):
                body = code[switch.end():match_variables.closing(code, switch.end() - 1)]
                found += [(name, label) for label in re.findall(r"case %s:" % NUMBER, body)]
    assert found == []


def test_no_page_is_shown_by_number():
    """The first word of MSG_SHOW_PAGE is set just before the packet goes out."""
    found = []
    for name, _, code in sources():
        for given in arguments(code, "send_packet"):
            if given[0] != "MSG_SHOW_PAGE":
                continue
            holder = re.sub(r"^\(int\)", "", given[4]).lstrip("&")
            word = re.escape(holder) if "." in holder or re.search(r"\b%s = " % holder, code) else holder + r"\[0\]"
            values = re.findall(r"(?<![\w.])%s = ([^;]+);" % word, code)
            assert values, (name, holder)
            found += [(name, value) for value in values if not value.startswith("PAGE_")]
        if "case MSG_SHOW_PAGE:" in code and "switch (*message_words) {" in code:
            start = code.index("switch (*message_words) {", code.index("case MSG_SHOW_PAGE:"))
            body = code[start:match_variables.closing(code, code.index("{", start))]
            found += [(name, label) for label in re.findall(r"case %s:" % NUMBER, body)]
    assert found == []


def test_no_packet_carries_a_race_action_as_a_number():
    """Some code fills the packet itself: the car, then the action in the second word."""
    second = r"(?:\w+\.action|\w+\[1\]|\*\(int \*\)&\w+\[4\]) = ([^;]+);"
    found = []
    for name, _, code in sources():
        if re.search(r"send_packet\(MSG_(?:KEPT_)?CAR_ACTION\b", code):
            values = re.findall(second, code)
            assert values, name
            found += [(name, value) for value in values if not re.match(r"ACTION_|action$", value)]
    assert found == []


def test_an_action_that_nothing_sends_is_sent_nowhere():
    header = (match.SRC / "race_action.h").read_text(encoding="utf-8")
    unsent = re.findall(r"#define (ACTION_\w+) [^\n]*nothing sends it", header)
    handled = r"case %s:"
    found = [(name, action) for name, _, code in sources() for action in unsent
             if len(re.findall(r"\b%s\b" % action, code)) > len(re.findall(handled % action, code))]
    assert found == []
