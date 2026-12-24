"""Readable names for parameters and locals.

What a variable holds is worked out from how it is used: the table it indexes,
the parameter it is passed to, the member or call it is set from. Meanings
spread through calls in both directions, starting from the functions described
in src/match/signatures.tsv.

A parameter and a member of an invented frame structure can take any name. A
plain local cannot: its name decides its stack slot, so rename_locals picks
names that keep every local in the slot it has now.

    python tools/match_read.py variables               # rename in every file, keeping what stays EXACT
    python tools/match_read.py variables 0x4c17b0 --show
    python tools/match_variables.py 0x4c17b0           # the evidence for each variable of one function
    python tools/match_variables.py --missing          # called functions whose parameters have no names yet
"""
import argparse
import collections
import functools
import itertools
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match  # noqa: E402
from tools.match_decomp import bucket  # noqa: E402

NOT_CODE = re.compile(r'("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*)', re.S)
IDENTIFIER = re.compile(r"\b[A-Za-z_]\w*\b")
# Names that tools gave: Ghidra's, the decompiler's, and the letter pairs that were picked for their stack slot.
PLACEHOLDER = re.compile(r"(?:param_\d+|[ap]\d+|local_[0-9a-f]+(?:_[a-z])?|[a-z]{1,4}Var\d+|([a-z])\1(?:_[a-z])?|p?cache\d+)$")
DEFINITION = re.compile(r"(?m)^(?!extern\b|typedef\b|struct \w+ \{|#|//|/\*)([A-Za-z_][\w \t*]*(?:\n[ \t]*)?)\b(\w+)[ \t]*\(([^;{}]*?)\)\s*\{")
PROTOTYPE = re.compile(r"(?m)^(?!typedef\b|#|//|/\*)((?:extern )?[A-Za-z_][\w \t*()]*?)\b(\w+)[ \t]*\(([^;{}()]*)\);")
TYPE_NAMES = {"char", "short", "int", "long", "unsigned", "float", "double", "void", "code"}
KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if int long
register return short signed sizeof static struct switch typedef union unsigned void volatile while
near far huge cdecl pascal small interface index_t""".split())

# The meaning of each index of a table or member array.
INDEXES = {
    "teams": ("team",), "team_names": ("name",), "cars": ("car",), "drivers": ("driver",), "chassis": ("team", "seat"),
    "engines": ("engine",), "tracks": ("track",), "mechanics": ("mechanic",), "designers": ("designer",),
    "engineers": ("engineer",), "commercial_managers": ("manager",), "page_controls": ("control",),
    "panel_controls": ("control",), "windows": ("window",), "mail": ("team", "message"), "events": ("event",),
    "part_count": ("component",), "component_names": ("component",),
    ".part": ("component",), ".part_owned": ("component", "part"), ".contracts": ("contract",), ".tyres": ("tyre_set",),
    ".gear_speeds": ("gear",), ".lap_speed": ("sample",), ".best_speed": ("sample",), ".lap_zone": ("sample",),
    ".best_zone": ("sample",), ".facility_state": ("facility",), ".facility_races_left": ("facility",),
    ".line_progress": ("line",), ".line_work": ("line",), ".race_ledger": ("item",), ".year_ledger": ("item",), ".pit_lap": ("stop",), ".assistants": ("assistant",),
}
# Record sizes that no other table shares, for tables still written as byte offsets.
STRIDES = {0xe78: "team", 0x606: "car", 0xae: "driver", 0x1b0: "team"}
GLOBALS = {
    "player_team": "team", "focus_car": "car", "text_buffer": "text", "title_buffer": "title", "main_window": "handle",
    "active_control": "control", "panel_control": "control", "current_window": "window",
    "season_number": "season", "race_index": "race", "text_colour": "colour", "mouse_x": "x", "mouse_y": "y",
    "framebuffer": "screen", "saved_screen": "saved",
}
# What a variable is that keeps a copy of one of these.
COPIES = {"text_colour": "old_colour", "mouse_x": "old_mouse_x", "mouse_y": "old_mouse_y"}
# Members whose own name says too little without the record, or that hold another kind of value.
MEMBERS = {"x": "", "y": "", "id": "", "name": "", "value": "", "values": "", "kind": "kind", "person": "person",
           "in_use": "", "contracts": "contract", "tyres": "tyres", "handle": "handle"}
# Meanings that say little. Any other meaning beats them.
GENERIC = {"text", "value", "number", "buffer", "size", "pointer", "object", "flags", "roll"}
# Meanings that a function's parameter may not take from its callers: they describe the caller.
OWN = {"wparam", "lparam", "message", "variant", "roll", "entered", "control_value", "append", "other_car", "other_handle"} | set(COPIES.values())
STAFF = {"designer", "engineer", "mechanic", "manager"}
INDEX_ROLES = {role for roles in INDEXES.values() for role in roles} | {"driver_number", "player", "race", "person"}
COUNTERS = ("i", "j", "k", "n", "m", "h", "g", "f", "e", "d", "c", "b", "a", "p", "q", "r")


def code_only(text):
    return NOT_CODE.sub(lambda found: re.sub(r"[^\n]", " ", found[0]), text)


def in_code(text, change):
    parts = NOT_CODE.split(text)
    parts[::2] = [change(part) for part in parts[::2]]
    return "".join(parts)


def closing(text, at):
    """Place just after the bracket that closes the one at text[at]."""
    depth = 0
    for place in range(at, len(text)):
        if text[place] in "([{":
            depth += 1
        elif text[place] in ")]}":
            depth -= 1
            if depth == 0:
                return place + 1
    return len(text)


def split_list(text):
    """The parts of a comma-separated list, leaving commas inside brackets alone."""
    parts, depth, start = [], 0, 0
    for place, character in enumerate(text):
        if character in "([{":
            depth += 1
        elif character in ")]}":
            depth -= 1
        elif character == "," and depth == 0:
            parts.append(text[start:place].strip())
            start = place + 1
    tail = text[start:].strip()
    return parts + [tail] if tail or parts else []


CAST = re.compile(r"\(\s*(?:(?:unsigned|signed|const|struct)\s+)*[A-Za-z_]\w*\s*\**\s*\)\s*(?=[\w(&*])")
TYPE_WORD = re.compile(r"\(\s*(?:unsigned|signed|const|struct|char|short|int|long|void|H[A-Z]+|LP[A-Z]+|[A-Z]*PARAM|UINT|DWORD|BYTE|WORD|BOOL)\b")


@functools.lru_cache(maxsize=None)
def core(expression):
    """The expression without casts, brackets and the do-nothing spellings that settle operand order."""
    text = expression.strip()
    while True:
        before = text
        if text.startswith("(") and closing(text, 0) == len(text):
            text = text[1:-1].strip()
        cast = CAST.match(text)
        if cast and TYPE_WORD.match(text):
            text = text[cast.end():].strip()
        text = re.sub(r"^\(&([\w.]+)\)\[0\]$", r"\1", text)
        text = re.sub(r"^(.*[\w)\]])\s*\+ 0$", r"\1", text)
        text = re.sub(r"^(.*[\w)\]])\s*\* 1$", r"\1", text)
        text = re.sub(r"^0 \+ (.*)$", r"\1", text)
        if text == before:
            return text


class Function:
    """One source file: its function, parameters, locals and the places that say what they hold."""

    def __init__(self, text):
        self.text, self.code = text, code_only(text)
        found = list(DEFINITION.finditer(self.code))
        self.found = found[-1] if found else None
        self.name, self.parameters, self.locals, self.fields = None, [], [], {}
        if not self.found:
            return
        self.name = self.found[2]
        self.start = self.found.end() - 1
        self.end = closing(self.code, self.start)
        self.body = self.code[self.start:self.end]
        for item in split_list(self.found[3]):
            name = re.search(r"(\w+)\s*(?:\[[^]]*\]\s*)*$", item)
            self.parameters.append(name[1] if name and item != "void" else None)
        self.read_locals()

    def read_locals(self):
        """Fill locals with (name, declaration) in order, and fields with {frame variable: [(member, declaration)]}."""
        body, places = self.body, {}
        for found in re.finditer(r"\bstruct\s*(\w+\s*)?\{", body):
            end = closing(body, found.end() - 1)
            variable = re.match(r"\s*(\w+)\s*(?:\[[^]]*\]\s*)*;", body[end:])
            if variable:
                self.fields[variable[1]] = declared(body[found.end():end - 1])
                self.locals.append((variable[1], "struct"))
                places[variable[1]] = found.start()
                body = body[:found.start()] + re.sub(r"[^\n]", " ", body[found.start():end + variable.end()]) + body[end + variable.end():]
        for place in [0] + [found.end() for found in re.finditer(r"\{", body)][1:]:
            head = body[place + 1 if place == 0 else place:]
            self.locals += declared(head, stop=True)
        self.locals.sort(key=lambda local: places[local[0]] if local[0] in places else re.search(r"\b%s\b" % local[0], body).start())

    def variables(self):
        """Every name a value can be read through: parameters, locals and frame.member."""
        names = [name for name in self.parameters if name]
        for name, _ in self.locals:
            names += ["%s.%s" % (name, member) for member, _ in self.fields[name]] if name in self.fields else [name]
        return names


DECLARATION = re.compile(r"\s*((?:(?:const|register|static|volatile)\s+)*(?:(?:unsigned|signed)(?:\s+(?:char|short|int|long))?|struct\s+\w+|union\s+\w+|[A-Za-z_]\w*))(?:\s+|(?=\*))((?:\*\s*)*[A-Za-z_]\w*\s*(?:\[[^];]*\]\s*)*(?:=[^;]*)?(?:,[^;()]*)?);")


def declared(text, stop=False):
    """[(name, type and shape)] of the variables declared in text, in order; with stop, only those before the first statement."""
    found, place = [], 0
    text = re.sub(r"(?m)^\s*#[^\n]*", lambda line: " " * len(line[0]), text)
    while True:
        item = DECLARATION.match(text, place)
        if not item or item[1].split()[0] in ("return", "goto", "else", "case", "break", "continue", "typedef"):
            if stop or not item:
                return found
        for part in split_list(item[2]):
            name = re.match(r"((?:\*\s*)*)(\w+)\s*((?:\[[^]]*\]\s*)*)", part)
            if name:
                found.append((name[2], "%s %s%s" % (item[1], name[1].replace(" ", ""), name[3].strip())))
        place = item.end()


# --------------------------------------------------------------------------
# Meanings
# --------------------------------------------------------------------------

def signatures(path=None):
    """{function: (result, [parameter names])} from signatures.tsv; None stands for a meaning that is not proven."""
    path = path or match.SRC / "signatures.tsv"
    known = {}
    if not path.is_file():
        return known
    for line in path.read_text(encoding="utf-8").splitlines():
        columns = line.split("\t")
        if line.startswith("#") or len(columns) < 3 or columns[0] == "function":
            continue
        clean = [None if name == "-" else name for name in [columns[1]] + columns[2].split()]
        known[columns[0]] = (clean[0], clean[1:])
    return known


CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
NOT_CALLS = KEYWORDS | {"defined"}


class Evidence:
    """What one function says about its own variables, before anything is known about the functions it calls."""

    def __init__(self, function):
        self.function, self.votes, self.passes, self.sets, self.returns = function, collections.defaultdict(collections.Counter), [], [], []
        self.known = set(function.variables())
        if function.name:
            self.read()

    def variable(self, expression):
        name = core(expression)
        return name if name in self.known else None

    def vote(self, expression, role, weight):
        name = self.variable(expression)
        if name and role:
            self.votes[name][role] += weight

    def index(self, expression, roles, weight=10):
        """Vote for an index expression, which may be team * 3 + seat for a table of cars."""
        role = roles[0]
        self.vote(expression, role, weight)
        if role == "car":
            pair = re.match(r"^(.*?)\s*\* 3 \+ (.*)$", core(expression)) or re.match(r"^()(.*?) \+ (.*?)\s*\* 3$", core(expression))
            if pair:
                team, seat = (pair[1], pair[2]) if pair.lastindex == 2 else (pair[3], pair[2])
                self.vote(team, "team", weight)
                self.vote(seat, "seat", weight)
        elif role in ("team", "driver"):
            less = re.match(r"^(.*) - 1$", core(expression))
            if less and role == "driver":
                self.vote(less[1], "driver_number", weight)

    def read(self):
        body = self.function.body
        for found in re.finditer(r"(\.|->|\b)([A-Za-z_]\w*)\s*(?=\[)", body):
            name = ("." if found[1] in (".", "->") else "") + found[2]
            place = found.end()
            for role in INDEXES.get(name, ()):
                if place >= len(body) or body[place] != "[":
                    break
                end = closing(body, place)
                self.index(body[place + 1:end - 1], (role,))
                place = end
        for found in re.finditer(r"((?:\(&?)?[A-Za-z_][\w.]*(?:\)\[0\]| \+ 0\))?)\s*\* (0x[0-9a-f]+|\d+)\b", body):
            self.vote(found[1] if found[1].count("(") == found[1].count(")") else found[1].strip("(&"), STRIDES.get(int(found[2], 0)), 8)
        for found in CALL.finditer(body):
            if found[1] not in NOT_CALLS and (found.start() == 0 or body[found.start() - 1] not in ".>"):
                end = closing(body, found.end() - 1)
                self.passes.append((found[1], split_list(body[found.end():end - 1])))
        for found in re.finditer(r"([A-Za-z_][\w.]*)\s*=(?!=)\s*([^;{}]*?)(?=;|\) \{)", body):
            name = self.variable(found[1])
            if name and body[max(found.start() - 1, 0)] not in ".>]*&":
                self.sets.append((name, found[2]))
        for found in re.finditer(r"((?:[\w.]|->|\[[^][]*\])+)\s*(?:==|!=)\s*((?:[\w.]|->|\[[^][]*\])+)", body):
            for one, other in ((found[1], found[2]), (found[2], found[1])):
                self.vote(one, self.member(other), 3)
        for found in re.finditer(r"(?m)^\s*((?:[\w.]|->|\[[^][]*\])+\.\w+(?:\[[^][]*\])*) = ([^;=]+);", body):
            name = re.sub(r"\[[^][]*\]$", "", core(found[2]))
            self.vote(name, self.member(found[1]), 3)
        for found in re.finditer(r"\breturn ([^;]+);", body):
            self.returns.append(found[1])
        for found in re.finditer(r"\bfor \(\s*([\w.]+)\s*=[^;]*;[^;]*;[^;{]*?\b([\w.]+)(?:\+\+|--|\s*=\s*\2 [+-] 1)\)", body):
            if found[1] == found[2]:
                self.vote(found[1], "#counter", 3)
        for found in re.finditer(r"\bfor \(\s*;[^;]*;[^;{]*?\b([\w.]+)(?:\+\+|--|\s*=\s*\1 [+-] 1)\)", body):
            self.vote(found[1], "#counter", 3)
        for found in re.finditer(r"\bif \(([\w.]+)(?: != 0)?\)\s*\{?\s*(?:show_area|refresh_area|show_window_area)\(", body):
            self.vote(found[1], "redraw", 6)
        zeroed = {name for name, value in self.sets if core(value) == "0"}
        for found in re.finditer(r"(?m)^\s*([\w.]+)(?:\+\+|\s*=\s*\1 \+ 1);", body):
            if found[1] in zeroed and not re.search(r"\*\)?\(*%s\b" % re.escape(found[1]), body):
                self.vote(found[1], "#count", 2)
        for value in self.returns:
            if core(value) not in self.function.parameters:
                self.vote(value, "#result", 1)

    @staticmethod
    def member(expression):
        """The meaning of table[...].member, from the member's name."""
        found = re.match(r"^[\w]+(?:\[.*\])+\.(\w+)((?:\[.*\])?)$", core(expression))
        if not found or re.match(r"(?:field|unknown)_", found[1]):
            return None
        return MEMBERS.get(found[1], found[1]) or None

    def meaning(self, expression, roles, known, stored=False):
        """The meaning of any expression, given the roles of this function's variables."""
        text = core(expression)
        if stored and text in COPIES:
            return COPIES[text]
        if stored and TIME.search(text):
            return "time"
        if re.match(r"\(?rand\(\)", text):
            return "roll"
        if re.match(r"\*\(int \*\)\(DAT_(?:00692f9c|006e574c) \+ \((?:active|panel)_control << 6\)\)$|\w+_controls\[\w+\]\.value$", text):
            return "control_value"
        if text in roles:
            return None if roles[text].startswith("#") else roles[text]
        text = re.sub(r"^&", "", text)
        text = core(text)
        if text in GLOBALS:
            return GLOBALS[text]
        call = re.match(r"^(\w+)\s*\(", text)
        if call and closing(text, call.end() - 1) == len(text):
            return known.get(call[1], (None,))[0]
        return self.member(text)


TIME = re.compile(r"(?:_|\.)?fraction\b.*\* (?:0x3e8|1000)|\* (?:0x3e8|1000).*fraction\b", re.S)
AXES = {"x": "x", "y": "y", "mouse_x": "x", "mouse_y": "y", "left": "x", "top": "y"}


def used_whole(name, function):
    """Whether a member may be read together with the rest of its structure: by address, as an array, or by name."""
    variable, _, member = name.partition(".")
    if not member:
        return False
    whole = r"&\s*%s\b|(?<![\w.])%s\b(?!\s*[.;])" % (variable, variable)
    arrays = [other for other, shape in function.fields.get(variable, ()) if "[" in shape]
    if arrays:
        whole += r"|\b%s\s*\.\s*(?:%s)\b(?!\s*\[)" % (variable, "|".join(arrays))
    return re.search(whole, function.body) is not None


def follows_an_address(name, function):
    """Whether a local lies right above one whose address is used, with only other unread locals between them.

    The two may be pieces of one record, and then whoever gets the address reads this one too.
    """
    order = [item for item, _ in function.locals]
    slots = sorted(order, key=lambda item: (bucket(item), -order.index(item)))
    for lower in slots[slots.index(name.split(".")[0]) + 1:]:
        spelled = r"(?<![\w.])(?<!->)%s\b" % re.escape(lower)
        if re.search(r"&\s*" + spelled, function.body):
            return True
        rest = re.sub(r"\n[ \t]*%s(?:\.\w+)?(?:\[\w+\])* = [^;\n]*;(?=\n)" % spelled, "\n", function.body)
        rest = re.sub(r"\n[ \t]+[\w *]+\b%s(?:\[\w+\])*;|\} %s;" % (re.escape(lower), re.escape(lower)), "", rest)
        if re.search(spelled, rest):
            return False
    return False


# What the shape of a value says about the variable that keeps it.
SHAPES = [(re.compile(pattern), role) for pattern, role in (
    (r".*\bright\b[^,;]* - [^,;]*\bleft\b.*", "width"), (r".*\bbottom\b[^,;]* - [^,;]*\b(?:the_)?top\b.*", "height"),
    (r"strlen\([^()]*(?:\([^()]*\))*[^()]*\)", "length"), (r"(?:\(unsigned int\))?lparam & 0xffff", "low_word"),
    (r"\(?(?:\(unsigned int\))?lparam >> (?:0x10|16)\)?(?: & 0xffff)?", "high_word"),
    (r"GetDlgItem\(.*\)", "item_handle"), (r"ato[il]\(.*\)", "entered"))]
AREAS = {"x", "y", "left", "top", "right", "bottom"}


def shape_meaning(name, values, body):
    """What a variable is by the shape of its values, or by the statements around them: swap, highest and lowest."""
    spelled = re.escape(name)
    place = r"([\w.]+(?:\[[^][;]*\])+(?:\.\w+)?)"
    if re.search(r"(?<![\w.])%s = %s;\s*\1 = %s;\s*\2 = %s;" % (spelled, place, place, spelled), body):
        return "swap"
    for sign, role in ((">", "highest"), ("<", "lowest")):
        if re.search(r"\bif \((.+) %s %s\) \{\s*%s = \1;" % (sign, spelled, spelled), body):
            return role
    found = {next((role for pattern, role in SHAPES if pattern.fullmatch(value)), None) for value in values if value not in ("0", "1", "-1")}
    return found.pop() if len(found) == 1 else None


def weak_meaning(name, item, roles, named):
    """What a variable is when no table, call or member says so. Such a meaning stays inside its function."""
    if name in item.function.parameters:
        return None
    body = item.function.body
    values = [core(value) for variable, value in item.sets if variable == name]
    pattern = r"(?<![\w.])(?<!->)%s\b" % re.escape(name)
    declared = name.split(".")[-1]
    uses = len(re.findall(pattern, body)) - ("." not in name)
    stores = len(re.findall(r"\n[ \t]*%s(?:\[\w+\])* = [^;\n]*;(?=\n)" % pattern, body))
    own = sum(len(re.findall(pattern, value)) for value in values)
    filled = "] = {" in body and re.search(r"\b%s(?:\[\w+\])+ = \{" % re.escape(declared), body)
    if (stores or filled) and uses == stores and not own and not used_whole(name, item.function) and not follows_an_address(name, item.function):
        return "unread"
    if not values:
        return None
    if set(values) == {"0", "1"}:
        return "flag"
    shape = shape_meaning(name, values, body)
    if shape:
        return shape
    first = [value for value in values if value not in ("0", "1", "-1") and not re.search(pattern, value)]
    if not first:
        return None
    if any(TIME.search(value) for value in first):
        return "time"
    found = set()
    for value in first:
        if re.fullmatch(r"\w+", value):
            found.add(roles.get(value, "").lstrip("#") or (value if value in named else None))
            continue
        inner = value
        while re.search(r"\[[^][]*\]", inner):
            members = re.findall(r"\b\w+(?:\[[^][]*\])+\.(\w+)", inner)
            found.update((member if member in ("x", "y") else MEMBERS.get(member, member)) or None for member in members if not re.match(r"(?:field|unknown)_", member))
            inner = re.sub(r"\b\w+(?:\[[^][]*\])+(?:\.\w+)?", "0", inner, count=1) if members else re.sub(r"\[[^][]*\]", "", inner)
        if re.search(r"\w\s*\(", inner):
            return None
        axis = {AXES.get(roles.get(word, word)) for word in re.findall(r"\b[A-Za-z_]\w*\b", inner) if word not in TYPE_NAMES}
        if axis and not re.search(r"[*/%&|]", inner):
            found.update(axis if len(axis) == 1 else {None})
        elif axis:
            found.add(None)
    return found.pop() if len(found) == 1 else None


def settled(votes):
    """The meaning most votes agree on, or None. Meanings that start with # only help when there is nothing else."""
    real = collections.Counter({role: count for role, count in votes.items() if not role.startswith("#")})
    if not real:
        return next((role for role in ("#counter", "#count", "#result") if role in votes), None)
    if set(real) - GENERIC:
        real = collections.Counter({role: count for role, count in real.items() if role not in GENERIC})
    if len(set(real) & STAFF) > 1 and set(real) <= STAFF | {"driver", "driver_number"}:
        return "person"
    (role, count), *_ = real.most_common(1)
    return role if count * 3 >= sum(real.values()) * 2 else None


NAMED_GLOBALS = set()


def global_names():
    """The names in names.tsv that stand for data and not for functions."""
    if not NAMED_GLOBALS:
        NAMED_GLOBALS.update(name for name, va in match.ledger_names().items() if va >= match.GAME_CODE_END)
    return NAMED_GLOBALS


class Meanings:
    """The meaning of every variable of a set of functions, found by letting evidence spread through calls."""

    def __init__(self, texts, known=None, rounds=8, named=None):
        self.known = dict(signatures() if known is None else known)
        self.curated = set(self.known)
        self.evidence = {}
        for text in texts:
            function = Function(text)
            if function.name:
                self.evidence[function.name] = Evidence(function)
        self.roles = {name: {} for name in self.evidence}
        for name, item in self.evidence.items():
            if name in self.known:
                for parameter, role in zip(item.function.parameters, self.known[name][1]):
                    if parameter and role:
                        self.roles[name][parameter] = role
        self.settle(direct=True)
        for _ in range(rounds):
            if not self.settle():
                break
        named = NAMED_GLOBALS if named is None else named
        weak = [(name, variable, weak_meaning(variable, item, self.roles[name], named or global_names()))
                for name, item in self.evidence.items() for variable in item.function.variables()
                if PLACEHOLDER.match(variable.split(".")[-1]) and self.roles[name].get(variable, "#").startswith("#")
                and not self.roles[name].get(variable, "").startswith("#count")]
        for name, variable, role in weak:
            if role:
                self.roles[name][variable] = role

    def settle(self, direct=False):
        """One round. Variables that already have a meaning keep it."""
        fresh, callers = [], collections.defaultdict(collections.Counter)
        for name, item in self.evidence.items():
            votes = collections.defaultdict(collections.Counter)
            for variable, counts in item.votes.items():
                votes[variable].update(counts)
            for callee, values in item.passes:
                parameters = self.parameters(callee)
                for place, value in enumerate(values):
                    if place < len(parameters) and parameters[place]:
                        # f(&x) fills x in, so x holds what the parameter is about.
                        variable = item.variable(value) or item.variable(re.sub(r"^&", "", core(value)))
                        if variable:
                            votes[variable][parameters[place]] += 6
                        elif parameters[place] in AREAS:
                            moved = re.fullmatch(r"([\w.]+) [+-] (?:0x[0-9a-f]+|\d+)", core(value))
                            if moved and moved[1] in item.known:
                                votes[moved[1]][parameters[place]] += 2
                    elif not direct:
                        role = item.meaning(value, self.roles[name], self.known)
                        if role and role not in OWN:
                            callers[callee, place][role] += 1
                        elif not re.match(r"^-?(?:0x)?[0-9a-f]+$", core(value)):
                            callers[callee, place]["?"] += 0.34
            for variable, value in item.sets:
                role = item.meaning(value, {} if direct else self.roles[name], self.known, stored=True)
                if role:
                    votes[variable][role] += 15 if role == "time" else 5       # it beats a value that only starts the sum
            for variable, counts in votes.items():
                if variable not in self.roles[name]:
                    role = settled(counts)
                    if role:
                        fresh.append((name, variable, role))
        for (callee, place), counts in callers.items():
            if callee in self.evidence and place < len(self.evidence[callee].function.parameters):
                parameter = self.evidence[callee].function.parameters[place]
                role = settled(counts)
                if parameter and role and role != "?" and parameter not in self.roles[callee]:
                    fresh.append((callee, parameter, role))
        changed = 0
        for name, variable, role in fresh:
            if self.roles[name].get(variable, "#").startswith("#") and self.roles[name].get(variable) != role:
                self.roles[name][variable] = role
                changed += 1
        return changed

    def parameters(self, callee):
        if callee in self.known and self.known[callee][1]:
            return self.known[callee][1]
        if callee in self.evidence:
            roles = self.roles[callee]
            return [None if roles.get(name, "#").startswith("#") else roles[name] if PLACEHOLDER.match(name or "") else name
                    for name in self.evidence[callee].function.parameters]
        return []


# --------------------------------------------------------------------------
# Names
# --------------------------------------------------------------------------

def spellings(role):
    """Names for a meaning, best first."""
    if role == "#counter":
        return list(COUNTERS)
    role = role.lstrip("#")
    first = [role, "the_" + role, "this_" + role] + ([role + "_index"] if role in INDEX_ROLES else [])
    return first + (["other_" + role] if role in INDEX_ROLES else []) + ["%s_%d" % (role, number) for number in range(2, 10)] + \
        ["%s_%s" % (role, letter) for letter in "abcdefghijklmnop"]


def numbered(role):
    """team, other_team, team_3, ...; or text, text_2, text_3, ... for what is not an index."""
    role = role.lstrip("#")
    return [role, "other_" + role if role in INDEX_ROLES else role + "_2"] + ["%s_%d" % (role, count) for count in range(3, 60)]


def rename_free(names, roles, taken):
    """{old: new} for variables whose name decides nothing."""
    changes, taken = {}, set(taken)
    for name in names:
        role = roles.get(name)
        if not role or not PLACEHOLDER.match(name.split(".")[-1]):
            continue
        for new in COUNTERS if role == "#counter" else numbered(role):
            if new not in taken and new not in KEYWORDS:
                changes[name] = new
                taken.add(new)
                break
    return changes


def given_spellings(words):
    """Names for a variable a reader described with several words: any of the words itself before a longer form of one."""
    longer = [spellings(word)[1:] for word in words]
    return list(words) + [name for forms in itertools.zip_longest(*longer) for name in forms if name]


NUMBERED = re.compile(r"(?:the|this)_(\w+)|(\w+?)_(?:\d+|[a-p])$")


def rename_locals(names, roles, taken, width=400, given=None):
    """{old: new} for plain locals, given in declaration order, that leaves every one in its stack slot.

    The compiler hands out slots by bucket(name), and within one bucket the local declared last comes first.
    given holds {old: [word, ...]} from a reader. To make room for those words, a local that already has
    a spelling such as text_3 or the_text may take another spelling of the same word.
    """
    given = given or {}
    order = sorted(range(len(names)), key=lambda place: (bucket(names[place]), -place))
    paths = [(0, -1, -1, ())]
    for place in order:
        old, role = names[place], roles.get(names[place])
        choices = [(old, 0)]
        if role and PLACEHOLDER.match(old):
            choices = [(new, cost) for cost, new in enumerate(spellings(role)) if new not in taken and new not in KEYWORDS]
            choices.append((old, 60))
        elif given:
            same = NUMBERED.fullmatch(old)
            choices += [(new, 8 + cost) for cost, new in enumerate(spellings(same[1] or same[2])) if new != old and new not in taken and new not in KEYWORDS] if same else []
        if old in given:
            count = len(given[old])
            choices = [(new, cost if cost < count else 20 + cost) for cost, new in enumerate(given_spellings(given[old])) if new not in taken and new not in KEYWORDS]
            choices.append((old, 200))
        following = []
        for total, last, position, chosen in paths:
            for new, cost in choices:
                spot = bucket(new)
                if new not in chosen and (spot > last or (spot == last and place < position)):
                    following.append((total + cost, spot, place, chosen + (new,)))
        # Keep the cheapest few for every bucket, so that a dear choice early cannot be lost to cheap dead ends.
        paths, kept = [], collections.Counter()
        for path in sorted(following):
            if kept[path[1]] < width // 16:
                kept[path[1]] += 1
                paths.append(path)
    if not paths:
        return {}
    return {names[place]: new for place, new in zip(order, paths[0][3]) if names[place] != new}


def replaced(text, changes):
    """The text with whole names replaced in its function, never after a dot or an arrow.

    The declarations above the function stay: a param_1 there belongs to another function.
    """
    if not changes:
        return text
    start = Function(text).found.start()
    pattern = re.compile(r"(?<![\w.])(?<!->)(%s)\b" % "|".join(sorted(map(re.escape, changes), key=len, reverse=True)))
    return text[:start] + in_code(text[start:], lambda part: pattern.sub(lambda found: changes[found[1]], part))


def rename_members(text, function, changes):
    """The text with members of frame structures renamed, in the structure and in every use."""
    code = code_only(text)
    for variable in function.fields:
        own = {old.split(".")[1]: new for old, new in changes.items() if old.startswith(variable + ".")}
        if not own:
            continue
        names = "|".join(sorted(own, key=len, reverse=True))
        use = re.compile(r"\b(%s\s*\.\s*)(%s)\b" % (re.escape(variable), names))
        declaration = next(found for found in re.finditer(r"\bstruct\s*(?:\w+\s*)?\{", code)
                           if re.match(r"\s*%s\s*;" % re.escape(variable), code[closing(code, found.end() - 1):]))
        end = closing(code, declaration.end() - 1)
        inside = re.sub(r"\b(%s)\b" % names, lambda found: own[found[1]], text[declaration.end():end])
        text = text[:declaration.end()] + inside + text[end:]
        text = in_code(text, lambda part: use.sub(lambda found: found[1] + own[found[2]], part))
        code = code_only(text)
    return text


def named_prototypes(text, meanings, own):
    """The text with the parameters of declared functions named as in signatures.tsv or their own files."""
    def prototype(found):
        if found[2] == own:
            return found[0]
        items = split_list(found[3])
        parameters = (meanings.parameters(found[2]) + [None] * len(items))[:len(items)]
        names = [re.search(r"\b(\w+)\s*(?:\[[^]]*\])*$", item) for item in items]
        used = {name[1] for name, role in zip(names, parameters) if name and not role}
        for place, (item, name, role) in enumerate(zip(items, names, parameters)):
            if name and role and item != name[1] and name[1] not in TYPE_NAMES:
                new = next(option for option in numbered(role) if option not in used)
                used.add(new)
                items[place] = item[:name.start(1)] + new + item[name.end(1):]
        return "%s%s(%s);" % (found[1], found[2], ", ".join(items))
    return in_code(text, lambda part: PROTOTYPE.sub(prototype, part))


def outside_names(function):
    """Names the file uses for anything but members and its own variables, so no variable may take them."""
    own = {name for name in function.parameters if name} | {name for name, _ in function.locals}
    code = re.sub(r"\bstruct\s+\w+", "struct", function.code)
    head = PROTOTYPE.sub(lambda found: "%s%s();" % (found[1], found[2]), code[:function.found.start()])
    return set(re.findall(r"(?<![\w.])(?<!->)[A-Za-z_]\w*", head + function.name + code[function.start:])) - own


def proposals(text, meanings):
    """Versions of the text with more readable variables, boldest first."""
    function = Function(text)
    if not function.name:
        return []
    roles = meanings.roles.get(function.name, {})
    outside = outside_names(function)
    plain = [name for name, _ in function.locals]
    parameters = rename_free([name for name in function.parameters if name], roles, outside | set(plain) | set(function.parameters))
    locals_ = rename_locals(plain, roles, outside | set(function.parameters) | set(parameters.values()))
    members = {}
    for variable, items in function.fields.items():
        names = ["%s.%s" % (variable, name) for name, _ in items]
        members.update(rename_free(names, roles, {name for name, _ in items}))
    versions = []
    for changes, fields in (({**parameters, **locals_}, members), (parameters, members), ({**parameters, **locals_}, {}), (parameters, {}), ({}, members), ({}, {})):
        new = named_prototypes(replaced(rename_members(text, function, fields), changes), meanings, function.name)
        if new != text and new not in versions:
            versions.append(new)
    return versions


def named_by_hand(text, given):
    """(text, {old: new}) with the names a reader chose. given: {name: [word, ...]}, best word first.

    A member of a frame structure is given by its own name, or as _f.name when a local has the same one.
    """
    function = Function(text)
    outside, plain = outside_names(function), [name for name, _ in function.locals]
    parameters = [name for name in function.parameters if name]
    members = {"%s.%s" % (variable, name): name for variable, items in function.fields.items() for name, _ in items}
    wanted = {}
    for name, words in given.items():
        full = [name] if name in plain + parameters or name in members else [item for item, short in members.items() if short == name]
        if len(full) != 1:
            raise ValueError("%s has %s variable %s" % (function.name, "more than one" if full else "no", name))
        wanted[full[0]] = words

    def free(names, taken):
        changes, taken = {}, set(taken)
        for name in names:
            if name in wanted:
                changes[name] = next(new for new in given_spellings(wanted[name]) if new not in taken and new not in KEYWORDS)
                taken.add(changes[name])
        return changes
    changes = free(parameters, outside | set(plain) | set(parameters))
    changes.update(rename_locals(plain, {}, outside | set(parameters) | set(changes.values()), given={name: words for name, words in wanted.items() if name in plain}))
    fields = {}
    for variable, items in function.fields.items():
        fields.update(free(["%s.%s" % (variable, name) for name, _ in items], {name for name, _ in items}))
    return replaced(rename_members(text, function, fields), changes), {**changes, **fields}


# Words that name the same thing as a meaning, or one part or one use of it.
SYNONYMS = {
    "x": {"left", "right", "xpos", "position", "baseline", "chain"}, "y": {"top", "bottom", "line", "row", "position", "base"},
    "left": {"x"}, "top": {"y"}, "underline_x": {"x"}, "rect": {"area", "window_rect", "client_rect"}, "amount": {"x", "y", "cost"},
    "text": {"line", "name", "message", "label", "number", "title", "sign", "picture", "money", "digits", "question"},
    "name": {"text", "file", "path", "driver", "country"}, "trimmed": {"text", "name", "country", "manager", "sponsor"},
    "title": {"text", "message"}, "first": {"text", "name"}, "second": {"text", "name"}, "file_name": {"text"}, "new_name": {"text"},
    "session_name": {"text", "name"}, "lparam": {"text", "line"}, "handle": {"window", "target"}, "target": {"player"}, "window": {"target"},
    "number": {"count"}, "size": {"length", "count", "chunk"}, "time": {"minutes", "seconds", "fraction", "gap", "lap_time"},
    "data": {"packet", "text", "name", "page", "question", "answer", "message", "score", "block", "lparam"},
    "minutes": {"count"}, "seconds": {"count"}, "absent": {"amount"}, "touched": {"count"}, "kind": {"story", "action"}, "team_total": {"count"},
    "place": {"row"}, "picture": {"row", "place"}, "position": {"rank", "place"}, "condition": {"wear"}, "file": {"handle"}, "stream": {"file"},
    "table": {"order"}, "teams": {"team"}, "team": {"teams"}, "country": {"table"}, "assistants": {"assistant"}, "tyres": {"tyre_set"}, "buffer": {"gap", "format"},
    "size_of_difference": {"distance"}, "screen": {"position"}, "livery": {"helmet"}, "value": {"line", "item", "row"}, "old_x": {"left"},
    "other_subject": {"races"}, "part_allocation": {"value"}, "control": {"mode"}, "line_progress": {"price"},
}
# Names that say how a variable is used and claim no meaning.
NEUTRAL = {"value", "result", "counter", "swap", "flag", "unread", "index", "buffer", "first", "second", "third", "saved", "cursor", "roll", "object", "pointer", "size", "data", "table"}


def conflicts(meanings, exceptions=()):
    """[(function, local, meaning)] of the locals whose name states a meaning that other evidence contradicts.

    A name such as i, value or result claims nothing. A name that is itself a meaning somewhere in the program
    (driver, width) does, and it misleads when this variable indexes teams or holds a place on the screen.
    """
    vocabulary = {role.lstrip("#") for roles in meanings.roles.values() for role in roles.values()} - NEUTRAL
    found = []
    for name, item in sorted(meanings.evidence.items()):
        for local, _ in item.function.locals:
            role = meanings.roles[name].get(local, "#")
            form = NUMBERED.fullmatch(local)
            base = (form[1] or form[2]) if form else local
            again = NUMBERED.fullmatch(base)
            base = (again[1] or again[2]) if again else base
            if role.startswith("#") or role in NEUTRAL or base not in vocabulary or base in SYNONYMS.get(role, ()) or set(base.split("_")) & set(role.split("_")):
                continue
            if (name, local) not in exceptions:
                found.append((name, local, role))
    return found


def all_meanings():
    return Meanings([path.read_text(encoding="utf-8") for path in match.source_files()])


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", help="functions to explain")
    parser.add_argument("--missing", action="store_true", help="list called functions with unnamed parameters, most called first")
    parser.add_argument("--conflicts", action="store_true", help="list locals whose name states another meaning than the evidence")
    arguments = parser.parse_args(argv)
    meanings = all_meanings()
    if arguments.conflicts:
        for name, local, role in conflicts(meanings):
            print("%-36s %-24s holds %s" % (name, local, role))
    if arguments.missing:
        calls = collections.Counter(callee for item in meanings.evidence.values() for callee in {name for name, _ in item.passes})
        for name, count in calls.most_common():
            if name in meanings.evidence and None in meanings.parameters(name) and meanings.evidence[name].function.parameters != [None]:
                print("%4d  %s(%s)" % (count, name, ", ".join(role or "-" for role in meanings.parameters(name))))
    for address in arguments.addresses:
        function = Function(match.find_source(int(address, 16)).read_text(encoding="utf-8"))
        for variable in function.variables():
            votes = meanings.evidence[function.name].votes.get(variable, {})
            print("%-24s %-20s %s" % (variable, meanings.roles[function.name].get(variable, "-"), dict(votes)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
