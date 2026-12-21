"""Tune scored Ghidra starters with semantics-preserving compiler-shape rewrites.

Every rewritten candidate is compiled and compared by ``tools/match.py``; only
byte-exact candidates are committed to ``src/match/`` by the tuning loop.
"""
import argparse
import concurrent.futures
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match

RELATIONAL_SIMPLE = re.compile(
    r"\b([A-Za-z_]\w*)\s*(<=|>=|<|>)\s*([A-Za-z_]\w*)\b")


def relational_comparison_zeroes(source):
    """Add folded-away zeroes to either side of relational comparisons.

    VC2 canonicalises cmp operand order invariantly for plain spellings, but a
    0 + x expression tree flips which operand it materialises in a register.
    """
    left = RELATIONAL_SIMPLE.sub(r"0 + \1 \2 \3", source)
    right = RELATIONAL_SIMPLE.sub(r"\1 \2 0 + \3", source)
    variants = {}
    if left != source:
        variants["relational-left-zero"] = left
    if right != source:
        variants["relational-right-zero"] = right
    return variants


LOOP_INIT_MERGE = re.compile(
    r"(?m)^(?P<indent>\s+)(?P<pre>[A-Za-z_]\w*) = (?P<value>[^;]+);\n"
    r"(?P=indent)for \((?P<init>[A-Za-z_]\w* = [^;]+);(?P<rest>[^\n]*\n)"
)


def merge_loop_initialisers(source):
    """Move a scalar store immediately before a for-loop into that loop's initializer."""
    variants = {}

    def loop_then_preloop(found):
        if found["pre"] == found["init"].split("=", 1)[0].strip():
            return found.group(0)
        variants["loop-then-preloop"] = True
        return "%sfor (%s, %s = %s;%s" % (
            found["indent"], found["init"], found["pre"], found["value"], found["rest"])

    merged = LOOP_INIT_MERGE.sub(loop_then_preloop, source)
    if "loop-then-preloop" in variants:
        variants["loop-then-preloop"] = merged
    return variants


SIGNED_LOCAL = re.compile(r"(?m)^(\s*)(?:undefined4|uint) (local_\w+);")


def signed_local_scalars(source):
    """Declare width-only scalar locals as signed ints instead of unsigned-width types."""
    changed = SIGNED_LOCAL.sub(r"\1int \2;", source)
    return {"signed-locals": changed} if changed != source else {}


def negative_range_comparisons(source):
    """Spell negative-one boundary tests as algebraically identical zero-boundary tests."""
    changed = re.sub(r"\b([A-Za-z_]\w*)\s*<=\s*-1\b", r"\1 < 0", source)
    changed = re.sub(r"\b([A-Za-z_]\w*)\s*>\s*-1\b", r"\1 >= 0", changed)
    changed = re.sub(r"-1\s*<\s*([A-Za-z_]\w*)", r"\1 >= 0", changed)
    changed = re.sub(r"-1\s*>=\s*([A-Za-z_]\w*)", r"\1 <= 0", changed)
    return {"negative-range": changed} if changed != source else {}



def sparse_switch_chains(source):
    """Rewrite a repeated equality if/else-if chain as a sparse switch."""
    lines = source.splitlines(True)
    variants = {}
    first_header = re.compile(r"^(?P<indent>\s*)if \((?P<expr>[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?) == (?P<value>(?:0x)?[0-9a-fA-F]+|\d+)\) \{\s*$")

    for start, line in enumerate(lines):
        found = first_header.match(line)
        if not found:
            continue
        indent = found["indent"]
        expr = found["expr"]
        cases = []
        position = start
        end = None
        default_body = None
        valid = True

        while True:
            if position == start:
                header = first_header.match(lines[position])
            else:
                elif_pattern = re.compile(
                    r"^" + re.escape(indent) + r"else if \(" + re.escape(expr) +
                    r" == ((?:0x)?[0-9a-fA-F]+|\d+)\) \{\s*$"
                )
                header = elif_pattern.match(lines[position])
            if not header:
                valid = False
                break
            value = header["value"] if position == start else header.group(1)
            close = position + 1
            while close < len(lines) and lines[close] != indent + "}\n":
                close += 1
            if close >= len(lines):
                valid = False
                break
            cases.append((value, lines[position + 1:close]))

            next_line = close + 1
            if next_line < len(lines) and lines[next_line].startswith(indent + "else if (" + expr + " == "):
                position = next_line
                continue
            if next_line < len(lines) and lines[next_line] == indent + "else {\n":
                default_close = next_line + 1
                while default_close < len(lines) and lines[default_close] != indent + "}\n":
                    default_close += 1
                if default_close >= len(lines):
                    valid = False
                    break
                default_body = lines[next_line + 1:default_close]
                end = default_close + 1
            else:
                end = close + 1
            break

        if not valid or len(cases) < 2 or end is None:
            continue

        replacement = [indent + "switch (" + expr + ") {\n"]
        for value, body in cases:
            replacement.append(indent + "case " + value + ":\n")
            replacement.extend(body)
            replacement.append(indent + "  break;\n")
        if default_body is not None:
            replacement.append(indent + "default:\n")
            replacement.extend(default_body)
            replacement.append(indent + "  break;\n")
        replacement.append(indent + "}\n")
        changed = lines[:start] + replacement + lines[end:]
        variants["sparse-switch-chain-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants

def final_switch_break(source):
    """Add a terminal `break` to the last switch case when Ghidra omitted it."""
    switch_at = source.rfind("switch")
    if switch_at < 0:
        return {}
    opening = source.find("{", switch_at)
    if opening < 0:
        return {}
    depth = 0
    closing = -1
    for position in range(opening, len(source)):
        if source[position] == "{":
            depth += 1
        elif source[position] == "}":
            depth -= 1
            if depth == 0:
                closing = position
                break
    if closing < 0:
        return {}
    labels = list(re.finditer(r"\n(\s*)(?:case\b[^\n]*|default\s*:)", source[opening:closing]))
    if not labels:
        return {}
    tail = source[opening + labels[-1].start():closing]
    if "break;" in tail:
        return {}
    indent = labels[-1].group(1) + "  "
    line_start = source.rfind("\n", 0, closing) + 1
    changed = source[:line_start] + indent + "break;\n" + source[line_start:]
    return {"final-switch-break": changed}


GLOBAL_COPY = re.compile(r"^\s*(_?DAT_[0-9a-f]{8}) = (_?DAT_[0-9a-f]{8});")


def copy_propagated_global_reloads(source):
    """Use an assigned destination global for later copies of its right-hand side."""
    lines = source.splitlines(True)
    variants = {}
    number = 0
    for index, line in enumerate(lines):
        found = GLOBAL_COPY.match(line)
        if not found:
            continue
        destination, original = found.groups()
        pattern = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(original))

        first = lines[:]
        replaced_first = False
        for position in range(index + 1, len(lines)):
            if pattern.search(lines[position]):
                first[position] = pattern.sub(destination, lines[position], count=1)
                replaced_first = True
                break
        if replaced_first:
            variants["copy-prop-%d-first" % number] = "".join(first)

        tail = lines[index + 1:]
        changed_tail = [pattern.sub(destination, item) for item in tail]
        if changed_tail != tail:
            variants["copy-prop-%d-all" % number] = "".join(lines[:index + 1] + changed_tail)
        number += 1
    return variants


ADDRESSED_INDEX = re.compile(r"\(&?DAT_[0-9a-f]{8}\)\[([^\]]+)\]")


def indexed_comparison_zeroes(source):
    """Add folded-away zeroes to either side of indexed-memory comparisons."""
    lines = source.splitlines(True)
    left_lines = lines[:]
    right_lines = lines[:]
    changed_left = False
    changed_right = False
    for number, line in enumerate(lines):
        if "==" not in line and "!=" not in line:
            continue
        accesses = list(ADDRESSED_INDEX.finditer(line))
        if len(accesses) < 2:
            continue
        for which, target, flag in ((0, left_lines, "left"), (1, right_lines, "right")):
            found = accesses[which]
            index = found.group(1)
            if index.strip().startswith("0 +"):
                continue
            replacement = line[:found.start(1)] + "0 + " + index + line[found.end(1):]
            target[number] = replacement
            if which == 0:
                changed_left = True
            else:
                changed_right = True
    variants = {}
    if changed_left:
        variants["indexed-left-zero"] = "".join(left_lines)
    if changed_right:
        variants["indexed-right-zero"] = "".join(right_lines)
    return variants


STRIDE50 = re.compile(r"\(\s*([A-Za-z_]\w*)\s*\*\s*5\s*\+\s*-5\s*\)\s*\*\s*10")
CONSTANT_BEFORE_GLOBAL = re.compile(r"\+\s*(0x[0-9a-f]+|[0-9]+)\s*\+\s*(_?DAT_[0-9a-f]{8})\b")


def arithmetic_shapes(source):
    """Rewrite arithmetic in folded-away forms that tune VC2's evaluation order."""
    variants = {}
    changed = STRIDE50.sub(r"(\1 - 1) * 50", source)
    if changed != source:
        variants["stride-50"] = changed
    changed = CONSTANT_BEFORE_GLOBAL.sub(r"- -\1 + \2", source)
    if changed != source:
        variants["constant-before-memory"] = changed
    return variants


NESTED_PRODUCT_OFFSET = re.compile(
    r"\((?P<expr>[^;\n]+?)\s*\*\s*(?P<a>0x[0-9a-f]+|\d+)\s*-\s*(?P<c>0x[0-9a-f]+|\d+)\)\s*\*\s*(?P<b>0x[0-9a-f]+|\d+)"
)
DOUBLE_PRODUCT_ODD_OFFSET = re.compile(
    r"\b(?P<name>[A-Za-z_]\w*)\s*\*\s*2\s*-\s*(?P<c>0x[0-9a-f]+|\d+)"
)


def even_product_factorisation(source):
    """Offer factored spellings for multiplication-plus-offset arithmetic."""
    variants = {}
    for number, found in enumerate(NESTED_PRODUCT_OFFSET.finditer(source)):
        factor = int(found["a"], 0)
        offset = int(found["c"], 0)
        outer = int(found["b"], 0)
        if factor != offset:
            continue
        replacement = "(%s - 1) * %s" % (found["expr"].strip(), str(factor * outer))
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["factor-product-offset-%d" % number] = changed
        if number >= 7:
            break
    for number, found in enumerate(DOUBLE_PRODUCT_ODD_OFFSET.finditer(source)):
        offset = int(found["c"], 0)
        if offset < 1 or offset % 2 != 1:
            continue
        replacement = "(%s - %s) * 2 + 1" % (found["name"], str((offset + 1) // 2))
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["factor-double-offset-%d" % number] = changed
        if number >= 7:
            break
    return variants


TYPED_WORD_BYTE_ACCESS = re.compile(
    r"\*\((?P<type>u?int|unsigned int|undefined4) \*\)\((?P<base>&DAT_[0-9a-f]{8}) \+ "
    r"(?P<row>[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?\s*\*\s*(?:0x[0-9a-f]+|[0-9]+)) \+ "
    r"(?P<index>[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?) \* 4\)"
)


def typed_table_indexing(source):
    """Offer typed word-array indexing for manual byte-offset word-table accesses."""
    variants = {}
    for number, found in enumerate(TYPED_WORD_BYTE_ACCESS.finditer(source)):
        replacement = "((%s *)(%s + %s))[%s]" % (
            found["type"], found["base"], found["row"], found["index"])
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["typed-table-index-%d" % number] = changed
        if number >= 7:
            break
    return variants


EXTERN_SCALAR = re.compile(r"^extern (unsigned char|char|unsigned short|short|unsigned int|int) ([A-Za-z_]\w+);$")


def extern_sign_flips(source):
    """Flip one value-used extern scalar's signedness at a time."""
    lines = source.splitlines(True)
    variants = {}
    number = 0
    opposites = {
        "char": "unsigned char", "unsigned char": "char",
        "short": "unsigned short", "unsigned short": "short",
        "int": "unsigned int", "unsigned int": "int",
    }
    for index, line in enumerate(lines):
        found = EXTERN_SCALAR.match(line.rstrip("\n"))
        if not found or number >= 12:
            continue
        base, name = found.groups()
        rest = "".join(lines[index + 1:])
        value_use = re.search(r"(?<![A-Za-z0-9_&])%s\b" % re.escape(name), rest)
        indexed_use = re.search(r"\(&%s\)\s*\[" % re.escape(name), rest)
        if not value_use and not indexed_use:
            continue
        replacement = "extern %s %s;" % (opposites[base], name)
        changed = lines[:]
        changed[index] = replacement + ("\n" if line.endswith("\n") else "")
        variants["extern-sign-%d" % number] = "".join(changed)
        number += 1
    return variants


LOCAL_ARRAY = re.compile(r"(?m)^([ \t]+)(unsigned char|char|byte|uchar|undefined1|undefined|short|unsigned short|ushort|undefined2)(\s+\w+\s*\[[^\]]+\];)$")
ARRAY_OPPOSITES = {"char": "unsigned char", "unsigned char": "char", "byte": "char", "uchar": "char", "undefined1": "char",
                   "undefined": "char", "short": "unsigned short", "unsigned short": "short", "ushort": "short", "undefined2": "short"}


def local_array_sign_flips(source):
    """Flip one local byte or short array's signedness at a time (movsx against movzx/and on element loads)."""
    variants = {}
    for number, found in enumerate(list(LOCAL_ARRAY.finditer(source))[:12]):
        replacement = found[1] + ARRAY_OPPOSITES[found[2]] + found[3]
        variants["local-array-sign-%d" % number] = source[:found.start()] + replacement + source[found.end():]
    return variants


def nonzero_byte_tests(source):
    """Write byte nonzero tests as the equivalent positive boundary comparison."""
    changed = re.sub(r"\b([A-Za-z_]\w*)\s*!=\s*'\\0'", r"\1 > 0", source)
    return {"nonzero-byte-positive": changed} if changed != source else {}


def bounded_counter_loops(source):
    """Rewrite Ghidra's guarded infinite counter loop as a bounded for-loop."""
    pattern = re.compile(
        r"(?P<indent>  )(?P<var>[A-Za-z_]\w*) = 0;\n"
        r"(?P=indent)while\( true \) \{\n"
        r"(?P=indent)  if \((?P=var) < (?P<bound>[^)]+)\) \{\n"
        r"(?P=indent)  \}\n"
        r"(?P=indent)  else \{\n"
        r"(?P=indent)    return (?P<miss>[^;]+);\n"
        r"(?P=indent)  \}\n"
        r"(?P<body>(?:(?!\n  \}).)*?)"
        r"(?P=indent)  (?P=var) = (?P=var) \+ 1;\n"
        r"(?P=indent)\}\n"
        r"(?P=indent)return (?P<hit>[^;]+);\n",
        re.S,
    )

    def replace(found):
        body = found.group("body")
        if not body.rstrip().endswith("break;"):
            return found.group(0)
        body = body.rstrip()[:-len("break;")].rstrip() + " {\n      return " + found.group("hit") + ";\n    }\n"
        return (
            found.group("indent") + "for (" + found.group("var") + " = 0; " +
            found.group("var") + " < " + found.group("bound") + "; " +
            found.group("var") + " = " + found.group("var") + " + 1) {\n" +
            body + found.group("indent") + "}\n" +
            found.group("indent") + "return " + found.group("miss") + ";\n"
        )

    changed = pattern.sub(replace, source, count=1)
    return {"bounded-counter-loop": changed} if changed != source else {}


def branching_global_toggles(source):
    """Split a boolean global toggle into the branch-specific assignments."""
    pattern = re.compile(
        r"if \((?P<global>DAT_[0-9a-fA-F]+) != 0\) \{\n"
        r"(?P<then>(?:    .*\n)+?)"
        r"  \}\n"
        r"  else \{\n"
        r"(?P<else>(?:    .*\n)+?)"
        r"  \}\n"
        r"  (?P=global) = \(uint\)\((?P=global) == 0\);\n"
    )

    def replace(found):
        return (
            "if (%s != 0) {\n%s    %s = 0;\n  }\n"
            "  else {\n%s    %s = 1;\n  }\n"
        ) % (found.group("global"), found.group("then"), found.group("global"),
             found.group("else"), found.group("global"))

    changed = pattern.sub(replace, source, count=1)
    return {"branching-global-toggle": changed} if changed != source else {}

def type_creator_frames(source):
    """Rebuild the packed type-creator frame and test the creator result directly."""
    pattern = re.compile(
        r"  int iVar1;\n"
        r"  undefined4 local_14;\n"
        r"  undefined4 local_10;\n"
        r"  undefined4 local_c;\n"
        r"  undefined4 local_8;\n"
        r"  \n"
        r"  local_14 = 0x80000000;\n"
        r"  local_10 = 0x80000000;\n"
        r"  local_c = 0x13a;\n"
        r"  local_8 = 0xe2;\n"
        r"(?P<load>  LoadStringA\([^\n]+\n)"
        r"  iVar1 = FUN_004f78a0\((?P<args>[^\n]+)\);\n"
        r"  if \(iVar1 != 0\) \{\n"
    )

    def replace(found):
        args = found.group("args").replace("&local_14", "&s.local_14").replace("&DAT_006dace0", "s.text")
        return (
            "  struct {\n"
            "    undefined4 text;\n"
            "    undefined4 local_14;\n"
            "    undefined4 local_10;\n"
            "    undefined4 local_c;\n"
            "    undefined4 local_8;\n"
            "  } s;\n"
            "  \n"
            "  s.local_14 = 0x80000000;\n"
            "  s.local_10 = 0x80000000;\n"
            "  s.local_c = 0x13a;\n"
            "  s.local_8 = 0xe2;\n"
            + found.group("load") +
            "  s.text = (undefined4)&DAT_006dace0;\n"
            "  if (FUN_004f78a0(%s) != 0) {\n"
        ) % args

    changed = pattern.sub(replace, source, count=1)
    return {"type-creator-frame": changed} if changed != source else {}


def duplicate_loop_initialiser(source):
    """Reinsert stores Ghidra deduplicated from immediately before for-loop headers."""
    lines = source.splitlines(True)
    loops = []
    for index, line in enumerate(lines):
        found = re.match(r"^(\s*)for \(([A-Za-z_]\w* = [^;]+);", line)
        if found:
            loops.append((index, found.group(1), found.group(2)))
    variants = {}
    for number, (index, indent, initialiser) in enumerate(loops[:4]):
        changed = lines[:]
        changed.insert(index, indent + initialiser + ";\n")
        name = "duplicate-loop-init" if number == 0 else "duplicate-loop-init-%d" % number
        variants[name] = "".join(changed)
    return variants


SCALAR_EQUALITY = re.compile(r"\b((?:local|param)_\w+)\s*([=!]=)\s*((?:local|param)_\w+)\b")


def scalar_comparison_zeroes(source):
    """Add folded-away zeroes to either side of scalar equality comparisons."""
    lines = source.splitlines(True)
    left_lines = lines[:]
    right_lines = lines[:]
    changed_left = False
    changed_right = False
    for number, line in enumerate(lines):
        found = SCALAR_EQUALITY.search(line)
        if not found:
            continue
        left, operator, right = found.groups()
        if "0 +" not in left:
            replacement = line[:found.start(1)] + "(" + left + " + 0)" + line[found.end(1):]
            left_lines[number] = replacement
            changed_left = True
        if "0 +" not in right:
            replacement = line[:found.start(3)] + "(" + right + " + 0)" + line[found.end(3):]
            right_lines[number] = replacement
            changed_right = True
    variants = {}
    if changed_left:
        variants["scalar-left-zero"] = "".join(left_lines)
    if changed_right:
        variants["scalar-right-zero"] = "".join(right_lines)
    return variants


def signed_locals_and_externs(source):
    """Flip width-only locals and unsigned integer externs to signed int together."""
    changed = SIGNED_LOCAL.sub(r"\1int \2;", source)
    changed = re.sub(r"(?m)^extern unsigned int ([A-Za-z_]\w+);", r"extern int \1;", changed)
    return {"signed-locals-externs": changed} if changed != source else {}


def integer_boundary_comparisons(source):
    """Spell one inclusive integer boundary at a time as a strict comparison."""

    def constant(text, increment):
        base = 16 if text.lower().startswith("0x") else 10
        value = int(text, base) + increment
        return hex(value) if base == 16 else str(value)

    number = r"(?:0x[0-9a-f]+|[0-9]+)"
    atom = r"[A-Za-z_]\w*(?:\[[^\]]+\])?"
    operand = atom + r"(?:\s*[+-]\s*(?:" + atom + "|" + number + "))*"
    choices = []
    left = re.compile(r"\b(%s)\s*<=\s*(%s)" % (operand, number))
    for found in left.finditer(source):
        replacement = "%s < %s" % (found.group(1), constant(found.group(2), 1))
        choices.append((found.start(), found.end(), replacement))
    right = re.compile(r"\b(%s)\s*<\s*(%s)" % (number, operand))
    for found in right.finditer(source):
        replacement = "%s >= %s" % (found.group(2), constant(found.group(1), 1))
        choices.append((found.start(), found.end(), replacement))
    variants = {}
    for number, (start, end, replacement) in enumerate(sorted(choices)):
        if number >= 8:
            break
        name = "integer-boundary" if number == 0 else "integer-boundary-%d" % number
        variants[name] = source[:start] + replacement + source[end:]
    return variants


def nonzero_numeric_tests(source):
    """Write simple numeric nonzero tests as positive boundary comparisons."""
    changed = re.sub(r"\b((?:DAT|local|param)_\w*)\s*!=\s*0\b", r"\1 > 0", source)
    return {"nonzero-numeric-positive": changed} if changed != source else {}


def inline_single_use_call_results(source):
    """Inline a Ghidra temporary that only carries one adjacent call result."""
    lines = source.splitlines(True)
    variants = {}
    declaration = re.compile(r"^\s*(?:undefined\d|uint|int|char|byte|size_t) ((?:uVar|iVar|cVar|sVar)\w*);\s*$")
    assignment = re.compile(r"^(\s*)((?:uVar|iVar|cVar|sVar)\w*) = ([A-Za-z_]\w*\([^;\n]*\));\s*$")
    for index, line in enumerate(lines[:-1]):
        found = assignment.match(line)
        if not found:
            continue
        indent, name, call = found.groups()
        use_index = index + 1
        while use_index < len(lines) and not lines[use_index].strip():
            use_index += 1
        if use_index >= len(lines) or not re.search(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name), lines[use_index]):
            continue
        uses = len(re.findall(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name), source))
        if uses != 3:
            continue
        declaration_index = next((n for n, item in enumerate(lines) if declaration.match(item) and declaration.match(item).group(1) == name), None)
        if declaration_index is None:
            continue
        changed = lines[:]
        changed[use_index] = re.sub(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name), call, changed[use_index], count=1)
        changed[index] = ""
        changed[declaration_index] = ""
        variants["inline-call-result-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants


def direct_return_constants(source):
    """Return terminal constant assignments directly when Ghidra funnelled them through a local."""
    found_return = re.search(r"return ((?:iVar|uVar|local_|param_)\w+);", source)
    if not found_return:
        return {}
    variable = found_return.group(1)
    pattern = re.compile(r"(?m)^(\s*)%s = (-?(?:0x[0-9a-f]+|[0-9]+));" % re.escape(variable))
    variants = {}
    for number, found in enumerate(pattern.finditer(source)):
        replacement = "%sreturn %s;" % (found.group(1), found.group(2))
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["direct-return-constant-%d" % number] = changed
        if number >= 3:
            break
    return variants


def strict_integer_boundaries(source):
    """Spell strict integer boundaries as inclusive comparisons with an adjusted constant."""

    def constant(text, increment):
        base = 16 if text.lower().startswith("0x") else 10
        value = int(text, base) + increment
        return hex(value) if base == 16 else str(value)

    changed = re.sub(
        r"\b([A-Za-z_]\w*)\s*<\s*(0x[0-9a-f]+|[0-9]+)\b",
        lambda found: "%s <= %s" % (found.group(1), constant(found.group(2), -1)),
        source,
    )
    changed = re.sub(
        r"\b([A-Za-z_]\w*)\s*>=\s*(0x[0-9a-f]+|[0-9]+)\b",
        lambda found: "%s > %s" % (found.group(1), constant(found.group(2), -1)),
        changed,
    )
    return {"integer-boundary-strict": changed} if changed != source else {}


def invert_condition(condition):
    """Invert a simple comparison or a two-clause De Morgan condition."""
    condition = condition.strip()

    def split_logical(text, operator):
        depth = 0
        for index, character in enumerate(text):
            if character == "(":
                depth += 1
            elif character == ")":
                depth -= 1
            elif depth == 0 and text.startswith(operator, index):
                return text[:index], text[index + len(operator):]
        return None

    for operator in ("||", "&&"):
        split = split_logical(condition, operator)
        if split is not None:
            left, right = split
            inverted_left = invert_condition(left)
            inverted_right = invert_condition(right)
            if inverted_left is None or inverted_right is None:
                return None
            opposite = "&&" if operator == "||" else "||"
            return inverted_left + " " + opposite + " " + inverted_right

    outer = condition.startswith("(") and condition.endswith(")")
    inner = condition[1:-1] if outer else condition
    matches = list(re.finditer(r"==|!=|<=|>=|<|>", inner))
    if len(matches) != 1:
        return None
    inverse = {"==": "!=", "!=": "==", "<=": ">", ">": "<=", ">=": "<", "<": ">="}
    found = matches[0]
    inverted = inner[:found.start()] + inverse[found.group(0)] + inner[found.end():]
    return "(" + inverted + ")" if outer else inverted


def invert_if_else_branches(source):
    """Swap simple if/else bodies while inverting the guarding comparison."""
    lines = source.splitlines(True)
    variants = {}

    def close_block(start):
        depth = 0
        for index in range(start, len(lines)):
            depth += lines[index].count("{")
            depth -= lines[index].count("}")
            if depth == 0:
                return index
        return None

    for index, line in enumerate(lines):
        found = re.match(r"^(\s*)if \(([^\n]+)\) \{\s*$", line)
        if not found:
            continue
        indent, condition = found.groups()
        inverted = invert_condition(condition)
        if inverted is None:
            continue
        then_close = close_block(index)
        if then_close is None or then_close + 1 >= len(lines):
            continue
        if lines[then_close].strip() != "}" or lines[then_close + 1] != indent + "else {\n":
            continue
        else_close = close_block(then_close + 1)
        if else_close is None:
            continue
        then_body = lines[index + 1:then_close]
        else_body = lines[then_close + 2:else_close]
        changed = lines[:]
        changed[index] = indent + "if (" + inverted + ") {\n"
        changed[index + 1:else_close + 1] = else_body + [indent + "}\n", indent + "else {\n"] + then_body + [indent + "}\n"]
        variants["invert-if-else-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants


EMPTY_ELSE_BLOCK = re.compile(r"(?m)^(?P<indent>[ \t]*)else\s*\{\n(?:[ \t]*\n)?(?P=indent)\}\n")


def remove_empty_else_blocks(source):
    """Remove empty else arms that only add a jump around the if body."""
    variants = {}
    for number, found in enumerate(EMPTY_ELSE_BLOCK.finditer(source)):
        changed = source[:found.start()] + source[found.end():]
        variants["remove-empty-else-%d" % number] = changed
        if number >= 5:
            break
    return variants


def invert_if_without_else(source):
    """Move a simple if body into an else arm while inverting its comparison."""
    lines = source.splitlines(True)
    variants = {}

    def close_block(start):
        depth = 0
        for index in range(start, len(lines)):
            depth += lines[index].count("{")
            depth -= lines[index].count("}")
            if depth == 0:
                return index
        return None

    for index, line in enumerate(lines):
        found = re.match(r"^(\s*)((?:else\s+)?if) \(([^\n]+)\) \{\s*$", line)
        if not found:
            continue
        indent, keyword, condition = found.groups()
        inverted = invert_condition(condition)
        if inverted is None:
            continue
        close = close_block(index)
        if close is None:
            continue
        following = close + 1
        while following < len(lines) and not lines[following].strip():
            following += 1
        if following < len(lines) and lines[following].lstrip().startswith("else"):
            continue
        body = lines[index + 1:close]
        changed = lines[:]
        changed[index:close + 1] = [
            indent + keyword + " (" + inverted + ") {\n",
            indent + "}\n",
            indent + "else {\n",
        ] + body + [indent + "}\n"]
        variants["invert-empty-if-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants


def flag_controlled_do_whiles(source):
    """Rewrite a trailing empty/return flag test before `while (true)` as the loop condition."""
    lines = source.splitlines(True)
    variants = {}

    for index, line in enumerate(lines):
        found = re.match(r"^(\s*)if \(([A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?)\) \{\s*$", line)
        if not found:
            continue
        indent, flag = found.groups()
        cursor = index + 1
        while cursor < len(lines) and not lines[cursor].strip():
            cursor += 1
        if cursor < len(lines) and lines[cursor].strip() == "return;":
            cursor += 1
            while cursor < len(lines) and not lines[cursor].strip():
                cursor += 1
        if cursor >= len(lines) or lines[cursor] != indent + "}\n" or cursor + 1 >= len(lines):
            continue
        closing = re.match(r"^(\s*)\}\s*while\s*\(\s*true\s*\);\s*$", lines[cursor + 1])
        if closing is None:
            continue
        changed = lines[:]
        changed[index:cursor + 2] = [closing.group(1) + "} while (" + flag + " == 0);\n"]
        variants["flag-do-while-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants


def split_conjunction_guards(source):
    """Split a conjunctive body guard into equivalent early-return guards."""
    lines = source.splitlines(True)
    variants = {}

    def split_top_level(text, operator):
        depth = 0
        quote = None
        parts = []
        start = 0
        index = 0
        while index < len(text):
            character = text[index]
            if quote:
                if character == "\\":
                    index += 2
                    continue
                if character == quote:
                    quote = None
            elif character in ("'", '"'):
                quote = character
            elif character == "(":
                depth += 1
            elif character == ")":
                depth -= 1
            elif depth == 0 and text.startswith(operator, index):
                parts.append(text[start:index].strip())
                start = index + len(operator)
                index = start
                continue
            index += 1
        parts.append(text[start:].strip())
        return parts

    for index, line in enumerate(lines):
        found = re.match(r"^(\s*)if \((.*)\) \{\s*$", line)
        if not found or "&&" not in found.group(2):
            continue
        indent, condition = found.groups()
        clauses = split_top_level(condition, "&&")
        if len(clauses) < 2:
            continue
        inverted = []
        for clause in clauses:
            inverted_clause = invert_condition(clause)
            if inverted_clause is not None and inverted_clause.startswith("(") and inverted_clause.endswith(")"):
                inverted_clause = inverted_clause[1:-1]
            inverted.append(inverted_clause)
        if any(item is None for item in inverted):
            continue
        depth = line.count("{") - line.count("}")
        close = None
        for position in range(index + 1, len(lines)):
            depth += lines[position].count("{")
            depth -= lines[position].count("}")
            if depth == 0:
                close = position
                break
        if close is None:
            continue
        following = close + 1
        while following < len(lines) and not lines[following].strip():
            following += 1
        if following >= len(lines):
            continue
        returned = re.match(r"^%sreturn ([^;\n]+);\s*$" % re.escape(indent), lines[following])
        if not returned:
            continue
        value = returned.group(1).strip()
        replacement = []
        for clause in inverted:
            replacement.extend([
                indent + "if (" + clause + ") {\n",
                indent + "  return " + value + ";\n",
                indent + "}\n",
            ])
        body = []
        for body_line in lines[index + 1:close]:
            if body_line.startswith(indent + "  "):
                body_line = indent + body_line[len(indent + "  "):]
            body.append(body_line)
        changed = lines[:index] + replacement + body + lines[close + 1:]
        variants["split-conjunction-guard-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants


def parameter_sign_flips(source):
    """Flip one width-only or integer parameter's signedness at a time."""
    found = FUNCTION_HEAD.search(source)
    if not found:
        return {}
    return_type, name, parameter_text = found.groups()
    if parameter_text.strip() in ("", "void"):
        return {}
    parameters = [item.strip() for item in parameter_text.split(",")]
    opposites = {
        "undefined4": "int", "uint": "int", "unsigned int": "int", "int": "unsigned int",
        "undefined2": "short", "unsigned short": "short", "short": "unsigned short",
        "undefined1": "char", "byte": "char", "unsigned char": "char", "char": "unsigned char",
    }
    variants = {}
    for index, parameter in enumerate(parameters):
        parts = parameter.rsplit(" ", 1)
        if len(parts) != 2:
            continue
        base, parameter_name = parts
        if base not in opposites:
            continue
        changed_parameters = parameters[:]
        changed_parameters[index] = opposites[base] + " " + parameter_name
        replacement = "%s %s(%s)" % (return_type, name, ",".join(changed_parameters))
        variants["param-sign-%d" % len(variants)] = source[:found.start()] + replacement + source[found.end():]
        if len(variants) >= 6:
            break
    return variants


def parameter_width_widening(source):
    """Declare one narrow parameter at full stack width at a time."""
    found = FUNCTION_HEAD.search(source)
    if not found:
        return {}
    return_type, name, parameter_text = found.groups()
    if parameter_text.strip() in ("", "void"):
        return {}
    parameters = [item.strip() for item in parameter_text.split(",")]
    narrow = {"char", "byte", "undefined1", "unsigned char", "short", "undefined2", "unsigned short", "ushort"}
    variants = {}
    for index, parameter in enumerate(parameters):
        parts = parameter.rsplit(" ", 1)
        if len(parts) != 2 or parts[0] not in narrow:
            continue
        changed_parameters = parameters[:]
        changed_parameters[index] = "int " + parts[1]
        replacement = "%s %s(%s)" % (return_type, name, ",".join(changed_parameters))
        variants["param-width-%d" % len(variants)] = source[:found.start()] + replacement + source[found.end():]
        if len(variants) >= 6:
            break
    return variants


def callee_parameter_widening(source):
    """Declare one narrow game-callee parameter at full stack width at a time."""
    prototype = re.compile(r"^(?P<ret>[A-Za-z_]\w*)\s+(?P<name>FUN_[0-9a-f]{8})\((?P<params>[^;\n]*)\)\s*;\s*$")
    narrow = {"char", "byte", "undefined1", "unsigned char", "short", "undefined2", "unsigned short", "ushort"}
    lines = source.splitlines(True)
    variants = {}
    for line_index, line in enumerate(lines):
        found = prototype.match(line)
        if not found:
            continue
        parameters = [item.strip() for item in found.group("params").split(",")]
        if parameters == [""] or parameters == ["void"]:
            continue
        for parameter_index, parameter in enumerate(parameters):
            parts = parameter.rsplit(" ", 1)
            if len(parts) != 2 or parts[0] not in narrow:
                continue
            widened = parameters[:]
            widened[parameter_index] = "int " + parts[1]
            replacement = "%s %s(%s);\n" % (found.group("ret"), found.group("name"), ",".join(widened))
            changed = lines[:]
            changed[line_index] = replacement
            variants["callee-width-%d" % len(variants)] = "".join(changed)
            if len(variants) >= 8:
                return variants
    return variants


def split_return_expressions(source):
    """Store a composite return value in a temporary before returning it."""
    variants = {}
    pattern = re.compile(r"(?m)^(\s*)return ([^;\n]*[+*/-][^;\n]*);")
    for number, found in enumerate(pattern.finditer(source)):
        expression = found.group(2).strip()
        if expression.startswith("(") and expression.endswith(")") and not any(op in expression[1:-1] for op in "+*/-"):
            continue
        changed = re.sub(r"(?m)^  undefined1 local_pad\[[0-9]+\];\n\n", "", source)
        body = changed.find("\n{\n")
        if body < 0 or "int iVar1;" in changed:
            continue
        changed = changed[:body + 3] + "  int iVar1;\n\n" + changed[body + 3:]
        adjusted = pattern.search(changed)
        if not adjusted:
            continue
        replacement = "%siVar1 = %s;\n%sreturn iVar1;" % (adjusted.group(1), expression, adjusted.group(1))
        changed = changed[:adjusted.start()] + replacement + changed[adjusted.end():]
        variants["split-return-%d" % number] = changed
        if number >= 2:
            break
    return variants


def inverse_global_constant_propagation(source):
    """Reload a prior global instead of repeating the constant Ghidra propagated."""
    lines = source.splitlines(True)
    variants = {}
    assignment = re.compile(r"^(\s*)(_?DAT_[0-9a-f]{8}) = ((?:\([^()]*\)\s*)?-?(?:0x[0-9a-f]+|[0-9]+));\s*$")

    def constant_value(text):
        text = re.sub(r"^\([^()]*\)\s*", "", text.strip())
        try:
            return int(text, 16 if text.lower().startswith(("0x", "-0x")) else 10)
        except ValueError:
            return text

    prior = []
    for index, line in enumerate(lines):
        found = assignment.match(line)
        if not found:
            continue
        _, name, value = found.groups()
        for earlier_name, earlier_value in reversed(prior):
            if constant_value(earlier_value) != constant_value(value) or earlier_name == name:
                continue
            changed = lines[:]
            changed[index] = line.replace("= " + value + ";", "= " + earlier_name + ";", 1)
            variants["inverse-constant-prop-%d" % len(variants)] = "".join(changed)
            break
        prior.append((name, value))
        if len(variants) >= 4:
            break
    return variants


def hoist_loop_initialisers(source):
    """Move a duplicated preloop store back to the function-entry initialisation sequence."""
    lines = source.splitlines(True)
    variants = {}
    declaration = re.compile(r"^\s+(?:undefined\d|u?int|u?short|u?char|byte|int|char|short|HWND|HDC|RECT)(\s|\[| *)")
    for loop_index, loop_line in enumerate(lines):
        found_loop = re.match(r"^(\s*)for \(([A-Za-z_]\w*) = ([^;]+);", loop_line)
        if not found_loop:
            continue
        indent, variable, value = found_loop.groups()
        assignment_text = indent + variable + " = " + value + ";\n"
        assignment_index = None
        for index in range(loop_index - 1, max(-1, loop_index - 5), -1):
            if lines[index] == assignment_text:
                assignment_index = index
                break
            if lines[index].strip() and not lines[index].strip().startswith("//"):
                break
        if assignment_index is None:
            continue
        insert_index = None
        for index, line in enumerate(lines):
            if line == "{\n" or not line.strip():
                continue
            if line.lstrip().startswith("//") or declaration.match(line):
                continue
            if line.startswith("  ") and index < assignment_index:
                insert_index = index
                break
        if insert_index is None or insert_index == assignment_index:
            continue
        changed = lines[:]
        changed.pop(assignment_index)
        if assignment_index < insert_index:
            insert_index -= 1
        changed.insert(insert_index, assignment_text)
        variants["hoist-loop-init-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 4:
            break
    return variants


def zero_equality_tests(source):
    """Spell unsigned zero equality as the equivalent nonpositive comparison."""
    variants = {}
    changed = re.sub(r"\b((?:DAT|local|param)_\w*)\s*==\s*0\b", r"\1 <= 0", source)
    changed = re.sub(r"(\*\s*\([^)]*\)\s*\([^()]+\))\s*==\s*0\b", r"\1 <= 0", changed)
    if changed != source:
        variants["zero-equality-nonpositive"] = changed
        unsigned = changed.replace("*(int *)", "*(unsigned int *)")
        if unsigned != changed:
            variants["zero-equality-unsigned"] = unsigned
    return variants


def reverse_copy_chains(source):
    """Write a two-step copy chain in the opposite assignment order."""
    pattern = re.compile(
        r"(?m)^(?P<indent>\s+)(?P<first>(?:_?DAT|local)_\w*) = (?P<value>[^;\n]+);\n"
        r"(?P=indent)(?P<second>(?:_?DAT|local)_\w*) = (?P=first);"
    )
    variants = {}

    def replacement(found):
        return "%s%s = %s;\n%s%s = %s;" % (
            found["indent"], found["second"], found["value"],
            found["indent"], found["first"], found["second"])

    for number, found in enumerate(pattern.finditer(source)):
        changed = source[:found.start()] + replacement(found) + source[found.end():]
        variants["reverse-copy-chain-%d" % number] = changed
        if number >= 3:
            break
    return variants


def cache_global_addresses(source):
    """Force an address-of-global call argument through a 32-bit temporary."""
    variants = {}
    uses = [(found.start(), found.group(0)) for found in re.finditer(r"&(?:_?DAT_[0-9a-f]{8})\b", source)]
    for number, (position, spelling) in enumerate(uses[:8]):
        if position < 0:
            continue
        line_start = source.rfind("\n", 0, position) + 1
        statement_end = source.find(";\n", position)
        if statement_end < 0:
            continue
        statement = source[line_start:statement_end + 2]
        if "=" in statement.split("(", 1)[0] or "return" in statement:
            continue
        changed_statement = statement.replace(spelling, "iVar1", 1)
        assignment = "  iVar1 = (int)%s;\n" % spelling
        changed = source[:line_start] + assignment + changed_statement + source[statement_end + 2:]
        pad = re.search(r"(?m)^  undefined1 local_pad\[4\];\n\n", changed)
        if pad:
            changed = changed[:pad.start()] + "  int iVar1;\n\n" + changed[pad.end():]
        else:
            body = changed.find("\n{\n")
            if body < 0:
                continue
            changed = changed[:body + 3] + "  int iVar1;\n\n" + changed[body + 3:]
        variants["cache-global-address-%d" % number] = changed
    return variants


def merge_byte_locals(source):
    """Pack consecutive byte locals into the array shape preferred by VC++ 2."""
    runs = re.compile(r"(?m)(?:^  undefined1 (local_\w+);\n){2,}")
    variants = {}
    for number, found in enumerate(runs.finditer(source)):
        names = re.findall(r"^  undefined1 (local_\w+);\n", found.group(0), re.M)
        rest = source[:found.start()] + source[found.end():]
        for index, name in enumerate(names):
            rest = re.sub(r"\b%s\b" % re.escape(name), "local_4[%d]" % index, rest)
        declaration = "  undefined1 local_4[%d];\n" % len(names)
        changed = rest[:found.start()] + declaration + rest[found.start():]
        variants["merge-byte-locals-%d" % number] = changed
        if number >= 2:
            break
    return variants


def merge_adjacent_byte_arrays(source):
    """Merge adjacent byte arrays, preserving the second array's byte offset."""
    pattern = re.compile(
        r"(?m)^(?P<indent>  )undefined1 (?P<first>local_\w+) \[(?P<first_size>0x[0-9a-f]+|[0-9]+)\];\n"
        r"(?P=indent)undefined1 (?P<second>local_\w+) \[(?P<second_size>0x[0-9a-f]+|[0-9]+)\];\n"
    )
    variants = {}
    for number, found in enumerate(pattern.finditer(source)):
        first_size = int(found["first_size"], 0)
        second_size = int(found["second_size"], 0)
        first, second = found["first"], found["second"]
        declaration = "%sundefined1 %s [%d];\n" % (found["indent"], first, first_size + second_size)
        changed = source[:found.start()] + declaration + source[found.end():]
        indexed = re.compile(r"\b" + re.escape(second) + r"\s*\[([^\]]+)\]")
        changed = indexed.sub(lambda item: "%s[%s + %d]" % (first, item.group(1).strip(), first_size), changed)
        changed = re.sub(r"\b" + re.escape(second) + r"\b", "%s + %d" % (first, first_size), changed)
        variants["merge-byte-arrays-%d" % number] = changed
        if number >= 3:
            break
    return variants


def flatten_else_after_return(source):
    """Make an else-if following a guaranteed return an independent if."""
    pattern = re.compile(r"(?m)(return [^;\n]+;\n\s*}\n)(\s*)else if")
    variants = {}
    for number, found in enumerate(pattern.finditer(source)):
        replacement = found.group(1) + found.group(2) + "if"
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["flatten-return-else-%d" % number] = changed
        if number >= 3:
            break
    return variants


def unsigned_byte_casts(source):
    """Use zero-extending byte casts instead of sign-extending char casts."""
    variants = {}
    positions = [found.start() for found in re.finditer(re.escape("(char)"), source)]
    for number, position in enumerate(positions[:8]):
        changed = source[:position] + "(byte)" + source[position + len("(char)"):]
        variants["unsigned-byte-cast-%d" % number] = changed
    changed = source.replace("(char)", "(byte)")
    if changed != source:
        variants["unsigned-byte-cast"] = changed
    return variants


def hoist_case_before_default(source):
    """Move a case emitted after default back before the default arm."""
    lines = source.splitlines(True)
    variants = {}
    for index, line in enumerate(lines):
        found = re.match(r"^(\s*)default:\s*$", line)
        if not found:
            continue
        indent = found.group(1)
        end_default = index + 1
        while end_default < len(lines) and not re.match(r"^%s(?:case\b|default:|})" % re.escape(indent), lines[end_default]):
            end_default += 1
        if end_default >= len(lines) or not lines[end_default].lstrip().startswith("case "):
            continue
        end_case = end_default + 1
        while end_case < len(lines) and not re.match(r"^%s(?:case\b|default:|})" % re.escape(indent), lines[end_case]):
            end_case += 1
        changed = lines[:index] + lines[end_default:end_case] + lines[index:end_default] + lines[end_case:]
        variants["case-before-default-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 3:
            break
    return variants


def move_cached_global_addresses(source):
    """Move an address temporary from one use to another use of the same global."""
    variants = {}
    assignments = list(re.finditer(r"(?m)^  iVar1 = \(int\)(&(?:_?DAT_[0-9a-f]{8})\b);\n", source))
    for assignment_number, assignment in enumerate(assignments[:3]):
        spelling = assignment.group(1)
        base = source[:assignment.start()] + source[assignment.end():]
        base = re.sub(r"(?<!int )\biVar1\b", spelling, base)
        uses = [found.start() for found in re.finditer(re.escape(spelling) + r"\b", base)]
        for use_number, position in enumerate(uses[:8]):
            line_start = base.rfind("\n", 0, position) + 1
            statement_end = base.find(";\n", position)
            if statement_end < 0:
                continue
            statement = base[line_start:statement_end + 2]
            if "=" in statement.split("(", 1)[0] or "return" in statement:
                continue
            changed_statement = statement.replace(spelling, "iVar1", 1)
            insertion = "  iVar1 = (int)%s;\n" % spelling
            changed = base[:line_start] + insertion + changed_statement + base[statement_end + 2:]
            variants["move-cached-address-%d-%d" % (assignment_number, use_number)] = changed
    return variants


def flip_global_copy_direction(source):
    """Flip one global-to-global copy whose direction Ghidra may have reversed."""
    pattern = re.compile(r"(?m)^(?P<indent>\s+)(?P<left>_?DAT_[0-9a-f]{8}) = (?P<right>_?DAT_[0-9a-f]{8});")
    variants = {}
    for number, found in enumerate(pattern.finditer(source)):
        if found["left"] == found["right"]:
            continue
        replacement = "%s%s = %s;" % (found["indent"], found["right"], found["left"])
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["flip-copy-direction-%d" % len(variants)] = changed
        if len(variants) >= 6:
            break
    return variants


def empty_nonzero_guards(source):
    """Reinsert an empty nonzero test Ghidra removed before a zero assignment."""
    pattern = re.compile(r"(?m)^(?P<indent>\s+)(?P<name>_?DAT_[0-9a-f]{8}) = 0;")
    variants = {}
    for number, found in enumerate(pattern.finditer(source)):
        indent, name = found["indent"], found["name"]
        guard = "%sif (%s != 0) {\n%s}\n" % (indent, name, indent)
        changed = source[:found.start()] + guard + source[found.start():]
        variants["empty-nonzero-guard-%d" % number] = changed
        if number >= 5:
            break
    return variants


def swap_adjacent_case_blocks(source):
    """Swap adjacent switch case blocks whose source order affects code layout."""
    lines = source.splitlines(True)
    variants = {}

    def block_end(start, indent):
        boundary = re.compile(r"^%s(?:case\b|default:|})" % re.escape(indent))
        index = start + 1
        while index < len(lines) and not boundary.match(lines[index]):
            index += 1
        return index

    case_line = re.compile(r"^(\s*)case\b[^:\n]*:\s*$")
    for start, line in enumerate(lines):
        found = case_line.match(line)
        if not found:
            continue
        indent = found.group(1)
        middle = block_end(start, indent)
        if middle >= len(lines) or not case_line.match(lines[middle] or "") or not lines[middle].startswith(indent):
            continue
        end = block_end(middle, indent)
        if end <= middle:
            continue
        changed = lines[:start] + lines[middle:end] + lines[start:middle] + lines[end:]
        variants["swap-cases-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 8:
            break
    return variants


def zero_indexed_global_operands(source):
    """Spell one global in an additive expression as a zero-indexed memory operand."""
    variants = {}
    for line_number, line in enumerate(source.splitlines(True)):
        if not any(token in line for token in ("+", "-", "==", "!=")) or line.lstrip().startswith(("extern ", "#")):
            continue
        for found in re.finditer(r"(?<![A-Za-z0-9_&])(_?DAT_[0-9a-f]{8})\b", line):
            spelling = "(&%s)[0]" % found.group(1)
            changed_lines = source.splitlines(True)
            changed_line = line[:found.start()] + spelling + line[found.end():]
            changed_lines[line_number] = changed_line
            variants["zero-index-global-%d" % len(variants)] = "".join(changed_lines)
            if len(variants) >= 10:
                return variants
    return variants


def index_zeroed_global_writes(source):
    """Restore a scalarised first-element write as an indexed zero initialisation."""
    lines = source.splitlines(True)
    variants = {}
    target_pattern = re.compile(r"^(?P<indent>\s+)_?(?P<name>DAT_[0-9a-f]{8}) = 0;\s*$")
    zero_local = re.compile(r"^\s+(?P<name>local_\w+) = 0;\s*$")
    for target_index, line in enumerate(lines):
        target = target_pattern.match(line)
        if not target:
            continue
        locals_before = []
        for earlier in lines[:target_index]:
            found_zero = zero_local.match(earlier)
            if found_zero and found_zero["name"] not in locals_before:
                locals_before.append(found_zero["name"])
        if len(locals_before) < 2:
            continue
        for index_local in locals_before[:3]:
            for value_local in locals_before[:3]:
                if index_local == value_local:
                    continue
                for stride in (8, 4):
                    replacement = "%s*(int *)(&%s + %s * %d) = %s;\n" % (
                        target["indent"], target["name"], index_local, stride, value_local)
                    changed = lines[:]
                    changed[target_index] = replacement
                    variants["indexed-zero-write-%d" % len(variants)] = "".join(changed)
                    if len(variants) >= 16:
                        return variants
    return variants


def fold_call_result_adjustments(source):
    """Fold a single later constant adjustment into a call-result assignment."""
    lines = source.splitlines(True)
    variants = {}
    assignment = re.compile(r"^(\s*)((?:iVar|uVar)\w*) = (FUN_[0-9a-f]{8}\([^;\n]*\));\s*$")
    for index, line in enumerate(lines):
        found = assignment.match(line)
        if not found:
            continue
        indent, name, call = found.groups()
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))
        if len(word.findall(source)) != 3:
            continue
        adjusted = re.compile(r"(?<![A-Za-z0-9_])%s\s*\+\s*(-?(?:0x[0-9a-f]+|[0-9]+))" % re.escape(name))
        for use_index in range(index + 1, len(lines)):
            use = adjusted.search(lines[use_index])
            if not use:
                continue
            changed = lines[:]
            changed[index] = indent + name + " = " + call + " + " + use.group(1) + ";\n"
            changed[use_index] = adjusted.sub(name, changed[use_index], count=1)
            variants["fold-call-adjust-%d" % len(variants)] = "".join(changed)
            break
        if len(variants) >= 4:
            break
    return variants


def remove_dead_result_returns(source):
    """Remove an uninitialised result temporary used only by a trailing return."""
    lines = source.splitlines(True)
    variants = {}
    declaration = re.compile(r"^(\s*)(?:undefined4|int|uint) ((?:uVar|iVar)\w*);\s*$")
    for index, line in enumerate(lines):
        found = declaration.match(line)
        if not found:
            continue
        name = found.group(2)
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))
        return_index = next((n for n in range(len(lines) - 1, index, -1) if re.match(r"^\s*return %s;\s*$" % re.escape(name), lines[n])), None)
        if return_index is None:
            continue
        changed = lines[:]
        changed[return_index] = ""
        if len(word.findall(source)) == 2:
            changed[index] = ""
        variants["remove-dead-result-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 3:
            break
    return variants


def local_type_widths(source):
    """Flip one scalar local's signedness or integer width at a time."""
    declaration = re.compile(
        r"(?m)^(  )(undefined1|byte|char|unsigned char|undefined2|short|ushort|unsigned short|undefined4|uint|int|unsigned int) ([A-Za-z_]\w*);"
    )
    signedness = {
        "char": "byte", "byte": "char", "unsigned char": "char",
        "short": "unsigned short", "ushort": "unsigned short", "unsigned short": "short",
        "int": "unsigned int", "uint": "unsigned int", "unsigned int": "int",
    }
    promotions = {
        "undefined1": "int", "byte": "int", "char": "int", "unsigned char": "int",
        "undefined2": "int", "short": "int", "ushort": "int", "unsigned short": "int",
        "undefined4": "int",
    }
    reductions = {"int": "short", "uint": "short", "unsigned int": "short", "undefined4": "short"}
    variants = {}
    for found in declaration.finditer(source):
        base = found.group(2)
        replacements = []
        if base in signedness:
            replacements.append(signedness[base])
        if base in promotions:
            replacements.append(promotions[base])
        elif base in reductions:
            replacements.append(reductions[base])
        for replacement in replacements[:2]:
            if replacement == base:
                continue
            changed = source[:found.start(2)] + replacement + source[found.end(2):]
            variants["local-type-%d" % len(variants)] = changed
            if len(variants) >= 10:
                return variants
    return variants


LOCAL_DECLARATION_LINE = re.compile(r"^  [A-Za-z_]\w*(?: [A-Za-z_]\w*)?[ *]+[A-Za-z_]\w*(?:\[[0-9]+\])?;\s*$")


def local_declaration_indices(lines):
    """Top-of-function simple declaration line indices."""
    opening = next((index for index, line in enumerate(lines) if line == "{\n"), None)
    if opening is None:
        return []
    indices = []
    index = opening + 1
    while index < len(lines):
        line = lines[index]
        if not line.strip():
            index += 1
            continue
        if LOCAL_DECLARATION_LINE.match(line):
            indices.append(index)
            index += 1
            continue
        break
    return indices


def reorder_local_declarations(source):
    """Swap or move simple declarations to tune VC2 stack-slot order."""
    lines = source.splitlines(True)
    indices = local_declaration_indices(lines)
    variants = {}
    for position in range(min(len(indices) - 1, 5)):
        first, second = indices[position], indices[position + 1]
        changed = lines[:]
        changed[first], changed[second] = changed[second], changed[first]
        variants["local-order-swap-%d" % position] = "".join(changed)
    pad_indices = [index for index in indices if "local_pad" in lines[index]]
    nonpad_indices = [index for index in indices if "local_pad" not in lines[index]]
    for number, pad_index in enumerate(pad_indices[:2]):
        for target_position in range(min(len(nonpad_indices), 3)):
            target = nonpad_indices[target_position]
            if target == pad_index:
                continue
            changed = lines[:]
            pad_line = changed.pop(pad_index)
            adjusted_target = target
            if pad_index < target:
                adjusted_target -= 1
            insert_at = adjusted_target + 1
            changed.insert(insert_at, pad_line)
            variants["local-pad-after-%d-%d" % (number, target_position)] = "".join(changed)
    return variants


FRAME_DECLARATION = re.compile(
    r"^  (?P<type>[A-Za-z_]\w*(?: [A-Za-z_]\w*)?)\s+"
    r"(?P<name>[A-Za-z_]\w*)\s*(?:\[(?P<size>[0-9]+)\])?;\s*$"
)


def frame_ordering_structs(source):
    """Offer contiguous local frames grouped into explicitly ordered structs."""
    lines = source.splitlines(True)
    indices = local_declaration_indices(lines)
    if len(indices) < 2 or re.search(r"\bstruct\s*\{", source):
        return {}
    declarations = []
    for index in indices:
        found = FRAME_DECLARATION.match(lines[index])
        if not found:
            return {}
        declarations.append(found)
    names = [found["name"] for found in declarations]
    if "s" in names or re.search(r"\bs\s*\.", source):
        return {}
    end = indices[-1] + 1
    prefix = "".join(lines[:indices[0]])
    suffix = "".join(lines[end:])
    variants = {}

    def build(order):
        fields = []
        for position in order:
            found = declarations[position]
            array = "[%s]" % found["size"] if found["size"] else ""
            fields.append("    %s %s%s;" % (found["type"], found["name"], array))
        struct = "  struct {\n" + "\n".join(fields) + "\n  } s;\n"
        body = suffix
        for name in names:
            body = re.sub(r"\b%s\b" % re.escape(name), "s." + name, body)
        return prefix + struct + body

    order = list(range(len(declarations)))
    variants["frame-struct-forward"] = build(order)
    variants["frame-struct-reverse"] = build(list(reversed(order)))
    return variants


LOADSTRING_LINE = re.compile(
    r"^(?P<indent>\s*)LoadStringA\([^\n]*?&(?P<buf>_?DAT_[0-9a-f]{8})[^\n]*\);\s*$"
)


def loadstring_address_slots(source):
    """Materialise repeated LoadString buffer addresses as ordered pointer slots."""
    if "s.slot" in source or source.count("LoadStringA(") < 3:
        return {}
    lines = source.splitlines(True)
    load_positions = []
    buffers = {}
    for index, line in enumerate(lines):
        found = LOADSTRING_LINE.match(line)
        if found:
            load_positions.append(index)
            buffers[index] = found["buf"]
    if len(load_positions) < 3:
        return {}

    uses = {}
    use_positions = {}
    for number, position in enumerate(load_positions):
        end = load_positions[number + 1] if number + 1 < len(load_positions) else len(lines)
        buffer_name = buffers[position]
        for use_position in range(position + 1, end):
            line = lines[use_position]
            if "&" + buffer_name in line and "LoadStringA(" not in line:
                uses[position] = (use_position, buffer_name)
                use_positions[use_position] = position
                break
    if len(uses) < 3:
        return {}

    slot_names = {}
    for number, position in enumerate(sorted(uses)):
        slot_names[position] = "slot%d" % number

    def build(reverse):
        output = []
        inserted = False
        for index, line in enumerate(lines):
            if index in use_positions:
                load_position = use_positions[index]
                buffer_name = uses[load_position][1]
                line = line.replace("&" + buffer_name, "s." + slot_names[load_position], 1)
            output.append(line)
            if not inserted and line.strip() == "{":
                ordered = [slot_names[pos] for pos in sorted(slot_names)]
                if reverse:
                    ordered.reverse()
                fields = "".join("    char *%s;\n" % name for name in ordered)
                output.append("  struct {\n" + fields + "  } s;\n")
                inserted = True
            if index in uses:
                buffer_name = uses[index][1]
                indent = LOADSTRING_LINE.match(lines[index])["indent"]
                output.append(indent + "s." + slot_names[index] + " = &" + buffer_name + ";\n")
        if not inserted:
            return source
        return "".join(output)

    forward = build(False)
    reverse = build(True)
    variants = {}
    if forward != source:
        variants["loadstring-slots-forward"] = forward
    if reverse != source:
        variants["loadstring-slots-reverse"] = reverse
    return variants


def byte_minus_one_literals(source):
    """Spell byte negative-one comparisons as their unsigned byte boundary value."""
    variants = {}
    pattern = re.compile(r"([=!]=)\s*-1\b")
    for found in pattern.finditer(source):
        line_start = source.rfind("\n", 0, found.start()) + 1
        line_end = source.find("\n", found.start())
        line = source[line_start:line_end]
        if "DAT_" not in line and "local_" not in line and "param_" not in line:
            continue
        changed = source[:found.start()] + found.group(1) + " 0xff" + source[found.end():]
        variants["byte-minus-one-%d" % len(variants)] = changed
        if len(variants) >= 6:
            break
    return variants


def byte_decrements(source):
    """Offer direct decrement forms for byte-memory decrement assignments."""
    variants = {}
    indexed = re.compile(
        r"(?m)^(?P<indent>\s+)\(&(?P<name>_?DAT_[0-9a-f]{8})\)\[(?P<index>[^\]]+)\] = "
        r"\(&(?P=name)\)\[(?P=index)\] \+ -1;"
    )
    for found in indexed.finditer(source):
        indent, name, index = found["indent"], found["name"], found["index"]
        access = "(&%s)[%s]" % (name, index)
        for kind, replacement in (("indexed-pre", indent + "--" + access + ";\n"), ("indexed-post", indent + access + "--;\n")):
            changed = source[:found.start()] + replacement + source[found.end():]
            variants["byte-decrement-%s-%d" % (kind, len(variants))] = changed
        if len(variants) >= 8:
            return variants
    patterns = [
        re.compile(r"(?m)^(?P<indent>\s+)\(&(?P<name>_?DAT_[0-9a-f]{8})\)\[0\] = (?P=name) \+ -1;"),
        re.compile(r"(?m)^(?P<indent>\s+)(?P<name>_?DAT_[0-9a-f]{8}) = (?P=name) \+ -1;"),
    ]
    for pattern in patterns:
        for found in pattern.finditer(source):
            indent, name = found["indent"], found["name"]
            for kind, replacement in (("pre", indent + "--" + name + ";\n"), ("post", indent + name + "--;\n")):
                changed = source[:found.start()] + replacement + source[found.end():]
                variants["byte-decrement-%s-%d" % (kind, len(variants))] = changed
            if len(variants) >= 8:
                return variants
    return variants


def concat31_call_arguments(source):
    """Drop Ghidra's reconstructed high bytes from CONCAT31 call arguments."""
    variants = {}
    positions = [found.start() for found in re.finditer(r"\bCONCAT31\(", source)]
    replacements = []
    for position in positions:
        opening = position + len("CONCAT31")
        depth = 1
        comma = None
        index = opening + 1
        while index < len(source) and depth:
            if source[index] == "(":
                depth += 1
            elif source[index] == ")":
                depth -= 1
                if depth == 0:
                    break
            elif source[index] == "," and depth == 1:
                comma = index
            index += 1
        if depth or comma is None:
            continue
        low = source[comma + 1:index].strip()
        if not low:
            continue
        replacements.append((position, index + 1, low))
    for number, (start, end, low) in enumerate(replacements[:8]):
        variants["concat-argument-%d" % number] = source[:start] + low + source[end:]
    if len(replacements) > 1:
        changed = source
        for start, end, low in reversed(replacements):
            changed = changed[:start] + low + changed[end:]
        variants["concat-argument-all"] = changed
    return variants


def copy_propagated_zero_parameters(source):
    """Copy a just-zeroed parameter into the next zeroed parameter."""
    pattern = re.compile(
        r"(?m)^(?P<indent>\s+)(?P<first>param_\w+) = 0;\n"
        r"(?P=indent)(?P<second>param_\w+) = 0;"
    )
    variants = {}
    for found in pattern.finditer(source):
        replacement = "%s%s = 0;\n%s%s = %s;" % (
            found["indent"], found["first"], found["indent"], found["second"], found["first"])
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["copy-zero-param-%d" % len(variants)] = changed
        if len(variants) >= 4:
            break
    return variants


def byte_increments(source):
    """Offer direct increment forms for byte-memory increment assignments."""
    variants = {}
    indexed = re.compile(
        r"(?m)^(?P<indent>\s+)\(&(?P<name>_?DAT_[0-9a-f]{8})\)\[(?P<index>[^\]]+)\] = "
        r"\(&(?P=name)\)\[(?P=index)\] \+ (?:'\\x01'|'\x01'|1);"
    )
    for found in indexed.finditer(source):
        indent, name, index = found["indent"], found["name"], found["index"]
        access = "(&%s)[%s]" % (name, index)
        direct = indent + access + "++;\n"
        spelling = indent + access + " = " + access + " + 1;\n"
        for kind, replacement in (("indexed-post", direct), ("indexed-spell", spelling)):
            changed = source[:found.start()] + replacement + source[found.end():]
            variants["byte-increment-%s-%d" % (kind, len(variants))] = changed
        if len(variants) >= 8:
            return variants
    patterns = [
        re.compile(r"(?m)^(?P<indent>\s+)\(&(?P<name>_?DAT_[0-9a-f]{8})\)\[0\] = (?P=name) \+ (?:'\\x01'|'\x01'|1);"),
        re.compile(r"(?m)^(?P<indent>\s+)(?P<name>_?DAT_[0-9a-f]{8}) = (?P=name) \+ (?:'\\x01'|'\x01'|1);"),
    ]
    for pattern in patterns:
        for found in pattern.finditer(source):
            indent, name = found["indent"], found["name"]
            direct = indent + name + "++;\n"
            unindexed = indent + name + " = " + name + " + 1;\n"
            for kind, replacement in (("post", direct), ("spell", unindexed)):
                changed = source[:found.start()] + replacement + source[found.end():]
                variants["byte-increment-%s-%d" % (kind, len(variants))] = changed
            if len(variants) >= 8:
                return variants
    return variants


MULTIPLICATION_ATOM = r"(?:param|local)_[A-Za-z0-9_]+|[sciu]Var[A-Za-z0-9_]+"
MULTIPLICATION = re.compile(r"\b(" + MULTIPLICATION_ATOM + r")\s*\*\s*(" + MULTIPLICATION_ATOM + r")\b")


def short_cast_sign_flips(source):
    """Flip one narrow short value cast's signedness at a time."""
    variants = {}
    pattern = re.compile(r"\((unsigned short|ushort|short)\)(?!\s*\*)")
    for found in pattern.finditer(source):
        replacement = "(short)" if found.group(1) in ("unsigned short", "ushort") else "(unsigned short)"
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["short-cast-sign-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


def multiplication_operand_swaps(source):
    """Swap operands of one simple commutative multiplication at a time."""
    variants = {}
    for found in MULTIPLICATION.finditer(source):
        if found.group(1) == found.group(2):
            continue
        replacement = found.group(2) + " * " + found.group(1)
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["swap-multiply-%d" % len(variants)] = changed
        if len(variants) >= 6:
            break
    return variants


def assigned_global_uses(source):
    """Propagate simple assigned global values forward, or undo that propagation."""
    lines = source.splitlines(True)
    variants = {}
    assignment = re.compile(r"^\s*(_?DAT_[0-9a-f]{8}) = ((?:param|local)_[A-Za-z0-9_]+|_?DAT_[0-9a-f]{8}|-?(?:0x[0-9a-f]+|[0-9]+));")
    for assign_index, line in enumerate(lines):
        found = assignment.match(line)
        if not found:
            continue
        destination, expression = found.groups()
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(expression))
        destination_word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(destination))
        for use_index in range(assign_index + 1, min(len(lines), assign_index + 25)):
            use_line = lines[use_index]
            if re.match(r"^\s*%s\s*=" % re.escape(destination), use_line):
                break
            if word.search(use_line):
                changed = lines[:]
                changed[use_index] = word.sub(destination, use_line, count=1)
                variants["global-use-forward-%d" % len(variants)] = "".join(changed)
                break
        for use_index in range(assign_index + 1, min(len(lines), assign_index + 25)):
            use_line = lines[use_index]
            if re.match(r"^\s*%s\s*=" % re.escape(destination), use_line):
                break
            if destination_word.search(use_line):
                changed = lines[:]
                changed[use_index] = destination_word.sub(expression, use_line, count=1)
                variants["global-use-inverse-%d" % len(variants)] = "".join(changed)
                break
        if len(variants) >= 12:
            break
    return variants


def zero_initialised_assignment_updates(source):
    """Spell conditional assignments to a zero-initialised local as additions."""
    lines = source.splitlines(True)
    variants = {}
    initialised = set()
    for index, line in enumerate(lines):
        zeroed = re.match(r"^\s*(local_\w+) = 0;\s*$", line)
        if zeroed:
            initialised.add(zeroed.group(1))
            continue
        assigned = re.match(r"^(\s*)(local_\w+) = (0x[0-9a-f]+|[1-9][0-9]*);\s*$", line)
        if not assigned or assigned.group(2) not in initialised:
            continue
        indent, name, value = assigned.groups()
        for kind, replacement in (
            ("add", indent + name + " = " + name + " + " + value + ";\n"),
            ("plus-eq", indent + name + " += " + value + ";\n"),
        ):
            changed = lines[:]
            changed[index] = replacement
            variants["zero-assign-%s-%d" % (kind, len(variants))] = "".join(changed)
        if len(variants) >= 8:
            break
    return variants


COMPARISON_ATOM = r"(?:_?DAT_[0-9a-f]{8}|(?:param|local)_[A-Za-z0-9_]+|[sciu]Var[A-Za-z0-9_]+)"
COMPARISON = re.compile(
    r"\b(" + COMPARISON_ATOM + r")\s*(==|!=|<=|>=|<|>)\s*(" + COMPARISON_ATOM + r")\b"
)
ADDRESS_COMPARISON_ATOM = (
    r"(?:_?DAT_[0-9a-f]{8}|(?:param|local)(?:_[A-Za-z0-9_]+)?(?:\.[A-Za-z_]\w*)?|[sciu]Var[A-Za-z0-9_]+)"
)
ADDRESS_COMPARISON = re.compile(
    r"\b(" + ADDRESS_COMPARISON_ATOM + r")\s*(==|!=|<=|>=|<|>)\s*(" + ADDRESS_COMPARISON_ATOM + r")\b"
)


def comparison_operand_swaps(source):
    """Swap comparison operands, reversing relational operators when needed."""
    inverse = {"==": "==", "!=": "!=", "<": ">", "<=": ">=", ">": "<", ">=": "<="}
    variants = {}
    for found in COMPARISON.finditer(source):
        replacement = found.group(3) + " " + inverse[found.group(2)] + " " + found.group(1)
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["swap-comparison-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


def zero_added_comparison_operands(source):
    """Add a zero term to one side of a comparison to tune VC++ operand trees."""
    variants = {}
    for number, found in enumerate(COMPARISON.finditer(source)):
        right = found.group(1) + " " + found.group(2) + " " + found.group(3) + " + 0"
        changed = source[:found.start()] + right + source[found.end():]
        variants["zero-add-comparison-right-%d" % number] = changed
        left = found.group(1) + " + 0 " + found.group(2) + " " + found.group(3)
        changed = source[:found.start()] + left + source[found.end():]
        variants["zero-add-comparison-left-%d" % number] = changed
        if number >= 7:
            break
    return variants


def scalar_comparison_addressing(source):
    """Offer address-of scalar spellings that tune comparison operand ordering."""
    variants = {}
    for number, found in enumerate(ADDRESS_COMPARISON.finditer(source)):
        for side, group in (("left", 1), ("right", 3)):
            atom = found.group(group)
            if not atom.startswith(("local", "param")):
                continue
            replacement = "(&%s)[0]" % atom
            changed = source[:found.start(group)] + replacement + source[found.end(group):]
            variants["compare-address-%s-%d" % (side, number)] = changed
        if number >= 7:
            break
    return variants


ADDITIVE_ATOM = COMPARISON_ATOM + r"|-?(?:0x[0-9a-f]+|[0-9]+)"
ADDITIVE = re.compile(r"\b(" + ADDITIVE_ATOM + r")\s*\+\s*(" + ADDITIVE_ATOM + r")\b")


def additive_operand_swaps(source):
    """Swap operands of one simple commutative addition at a time."""
    variants = {}
    for found in ADDITIVE.finditer(source):
        if found.group(1) == found.group(2):
            continue
        replacement = found.group(2) + " + " + found.group(1)
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["swap-add-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


UNIT_ADDITIVE = re.compile(r"\b([A-Za-z_]\w*)\s*\+\s*([A-Za-z_]\w*)\b")


def additive_unit_products(source):
    """Write repeated simple additions with a folded unit product on the left operand."""
    variants = {}
    expressions = []
    for found in UNIT_ADDITIVE.finditer(source):
        expression = found.group(0)
        if expression not in expressions:
            expressions.append(expression)
    for number, expression in enumerate(expressions[:8]):
        found = UNIT_ADDITIVE.fullmatch(expression)
        replacement = found.group(1) + " * 1 + " + found.group(2)
        changed = source.replace(expression, replacement)
        if changed != source:
            variants["unit-product-left-%d" % number] = changed
    return variants


def additive_constant_splits(source):
    """Reassociate one additive constant across a boundary to tune expression trees."""
    pattern = re.compile(r"(?<![A-Za-z0-9_])([+-])\s*(0x[0-9a-f]+|[1-9][0-9]*)\b")
    variants = {}
    for found in pattern.finditer(source):
        sign, text = found.groups()
        base = 16 if text.lower().startswith("0x") else 10
        value = int(text, base) + 1
        shifted = hex(value) if base == 16 else str(value)
        if sign == "+":
            replacement = "+ " + shifted + " - 1"
        else:
            replacement = "- " + shifted + " + 1"
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["split-add-constant-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


def adjacent_assignment_swaps(source):
    """Swap adjacent independent simple assignments to tune statement emission order."""
    lines = source.splitlines(True)
    variants = {}
    assignment = re.compile(r"^(\s*)((?:_?DAT|local|param|uVar|iVar|cVar|sVar)\w*) = ([^();\n]+);\s*$")
    for index in range(len(lines) - 1):
        first = assignment.match(lines[index])
        second = assignment.match(lines[index + 1])
        if not first or not second or first.group(1) != second.group(1):
            continue
        first_name, first_expression = first.group(2), first.group(3).strip()
        second_name, second_expression = second.group(2), second.group(3).strip()
        if first_name == second_name:
            continue
        if re.search(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(second_name), first_expression):
            continue
        if re.search(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(first_name), second_expression):
            continue
        changed = lines[:]
        changed[index], changed[index + 1] = changed[index + 1], changed[index]
        variants["swap-assignments-%d" % len(variants)] = "".join(changed)
        if len(variants) >= 8:
            break
    return variants


def cache_repeated_parameters(source):
    """Force one repeated simple parameter use through a cached stack local."""
    found_head = FUNCTION_HEAD.search(source)
    if not found_head:
        return {}
    parameters = []
    for parameter in found_head.group(3).split(","):
        parts = parameter.strip().rsplit(" ", 1)
        if len(parts) != 2:
            continue
        base, name = parts
        if "*" in base or not re.fullmatch(r"param_\w+", name):
            continue
        if base not in ("undefined4", "uint", "int", "unsigned int"):
            continue
        parameters.append(name)
    body_at = source.find("\n{\n", found_head.end())
    if body_at < 0:
        return {}
    body = source[body_at + 3:]
    variants = {}
    for parameter_name in parameters[:3]:
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(parameter_name))
        uses = [body_at + 3 + found.start() for found in word.finditer(body)]
        if len(uses) < 2:
            continue
        choices = uses[:1]
        if uses[-1] not in choices:
            choices.append(uses[-1])
        choices.append("all")
        for use_choice in choices[:3]:
            changed = source
            if use_choice == "all":
                changed = changed[:body_at + 3] + word.sub("local_cache", changed[body_at + 3:])
            else:
                changed = changed[:use_choice] + "local_cache" + changed[use_choice + len(parameter_name):]
            lines = changed.splitlines(True)
            declarations = local_declaration_indices(lines)
            pad_index = next((index for index in declarations if "undefined1 local_pad[4];" in lines[index]), None)
            if pad_index is not None:
                lines[pad_index] = "  int local_cache;\n"
                insert_at = max(index for index in declarations if index != pad_index) + 1 if len(declarations) > 1 else pad_index + 1
            else:
                insert_at = declarations[-1] + 1 if declarations else next((index + 1 for index, line in enumerate(lines) if line == "{\n"), 0)
                lines.insert(insert_at, "  int local_cache;\n")
                insert_at += 1
            lines.insert(insert_at, "  local_cache = %s;\n" % parameter_name)
            variants["cache-param-%d" % len(variants)] = "".join(lines)
            if len(variants) >= 6:
                return variants
    return variants


def narrowing_cast_removals(source):
    """Remove one narrowing value cast whose conversion may be redundant."""
    variants = {}
    for found in re.finditer(r"\((?:short|char|byte)\)(?!\s*\*)", source):
        changed = source[:found.start()] + source[found.end():]
        variants["remove-narrow-cast-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


def byte_pointer_casts(source):
    """Use a zero-extending byte pointee cast in place of one char pointee cast."""
    variants = {}
    for found in re.finditer(re.escape("(char *)"), source):
        changed = source[:found.start()] + "(byte *)" + source[found.end():]
        variants["byte-pointer-cast-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


def explicit_byte_value_casts(source):
    """Force one byte-global value use through an explicit zero-extending cast."""
    byte_names = set(re.findall(r"(?m)^extern (?:unsigned char|byte) (_?DAT_[0-9a-f]{8});", source))
    variants = {}
    for name in sorted(byte_names):
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))
        for line in source.splitlines(True):
            if line.lstrip().startswith("extern ") or not any(operator in line for operator in ("==", "!=", "<", ">", "&")):
                continue
            found = word.search(line)
            if not found:
                continue
            if line[max(0, found.start() - 6):found.start()] == "(byte)":
                continue
            changed_line = line[:found.start()] + "(byte)" + name + line[found.end():]
            changed = source.replace(line, changed_line, 1)
            variants["explicit-byte-cast-%d" % len(variants)] = changed
            break
        if len(variants) >= 6:
            break
    return variants


ADDRESS_LOCAL_ASSIGNMENT = re.compile(
    r"(?m)^(?P<indent>\s*)(?P<name>(?:iVar|uVar|local)\w*) = \(int\)&(?P<data>_?DAT_[0-9a-f]{8});\n"
)


def split_constant_address_locals(source):
    """Spill a repeated constant address into a second local slot."""
    variants = {}
    for number, found in enumerate(ADDRESS_LOCAL_ASSIGNMENT.finditer(source)):
        name, data = found["name"], found["data"]
        direct = re.search(r"&%s\b" % re.escape(data), source[found.end():])
        if not direct:
            continue
        direct_at = found.end() + direct.start()
        declaration = re.search(
            r"(?m)^  (undefined4|uint|int|unsigned int) %s;\n" % re.escape(name), source)
        scalar_type = declaration.group(1) if declaration else "int"
        if name.startswith("iVar"):
            suffix = 2
            while ("iVar%d" % suffix) in source:
                suffix += 1
            new_name = "iVar%d" % suffix
        else:
            new_name = name + "_copy"
            if new_name in source:
                continue
        changed = source
        if declaration:
            insert_at = declaration.end()
            changed = changed[:insert_at] + "  %s %s;\n" % (scalar_type, new_name) + changed[insert_at:]
            direct_at += len("  %s %s;\n" % (scalar_type, new_name))
        line_start = changed.rfind("\n", 0, direct_at) + 1
        line_end = changed.find("\n", direct_at)
        if line_end < 0:
            line_end = len(changed)
        line = changed[line_start:line_end]
        indent = line[:len(line) - len(line.lstrip())]
        spill = "%s%s = (int)&%s;\n" % (indent, new_name, data)
        changed = (changed[:direct_at] + new_name + changed[direct_at + len("&" + data):line_end] +
                   changed[line_end:])
        changed = changed[:line_start] + spill + changed[line_start:]
        changed = re.sub(r"(?m)^  undefined1 local_pad\[[0-9]+\];\n\n?", "", changed, count=1)
        variants["split-address-local-%d" % number] = changed
        if number >= 5:
            break
    return variants


LOCAL_CONSTANT_SCALAR = re.compile(r"(?m)^  (undefined4|uint|int|unsigned int) ([A-Za-z_]\w*);$")
CONSTANT_LOCAL_VALUE = re.compile(
    r"^(?:-?(?:0x[0-9a-fA-F]+|[0-9]+)|"
    r"\(\s*(?:int|uint|unsigned int|char\s*\*|byte\s*\*)\s*\)\s*&?_?DAT_[0-9a-f]{8}(?:\s*[+-]\s*(?:0x[0-9a-fA-F]+|[0-9]+))?)$"
)


def volatile_single_use_locals(source):
    """Keep a single-use constant local in memory by offering volatile storage."""
    variants = {}
    for found in LOCAL_CONSTANT_SCALAR.finditer(source):
        scalar_type, name = found.groups()
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))
        uses = [use for use in word.finditer(source) if use.start() < found.start() or use.start() >= found.end()]
        if len(uses) != 2:
            continue
        assignment = re.search(r"(?m)^\s*%s = ([^;\n]+);$" % re.escape(name), source)
        if not assignment or not CONSTANT_LOCAL_VALUE.fullmatch(assignment.group(1).strip()):
            continue
        declaration = found.group(0)
        replacement = "  volatile %s %s;" % (scalar_type, name)
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["volatile-local-%d" % len(variants)] = changed
        if len(variants) >= 6:
            break
    return variants


NEGATED_COMPARISON_MASK = re.compile(
    r"(?P<open>\()?-\s*(?:\(uint\)\s*)?\((?P<comparison>[^()]*(?:\([^()]*\)[^()]*)*(?:==|!=)[^()]*(?:\([^()]*\)[^()]*)*)\)"
    r"\s*&\s*(?P<mask>0x[0-9a-fA-F]+|[0-9]+)U?(?(open)\))"
)


MASKED_NONZERO_TEST = re.compile(
    r"&\s*(?P<mask>0x[0-9a-fA-F]+|[0-9]+)(?P<close>\))\s*(?P<neq>!=\s*0\b)"
)


def mask_equality_tests(source):
    """Spell power-of-two bit tests as equality against the whole mask."""
    variants = {}
    for found in MASKED_NONZERO_TEST.finditer(source):
        text = found["mask"]
        value = int(text, 16 if text.lower().startswith("0x") else 10)
        if value == 0 or value & (value - 1):
            continue

        close = found.start("close")
        depth = 1
        opening = close - 1
        while opening >= 0 and depth:
            if source[opening] == ")":
                depth += 1
            elif source[opening] == "(":
                depth -= 1
            opening -= 1
        if depth or opening < 0:
            continue
        opening += 1

        before = opening - 1
        while before >= 0 and source[before].isspace():
            before -= 1
        if before >= 0 and (source[before].isalnum() or source[before] == "_"):
            continue

        depth = 0
        for index in range(opening + 1, found.start()):
            if source[index] == "(":
                depth += 1
            elif source[index] == ")":
                depth -= 1
        if depth != 0:
            continue

        changed = source[:found.start("neq")] + "== " + text + source[found.end("neq"):]
        variants["mask-equality-%d" % len(variants)] = changed
        if len(variants) >= 8:
            break
    return variants


def nested_guard_conjunctions(source):
    """Merge nested positive guards, also offering the inverted empty-if form."""
    variants = {}

    def matching_parenthesis(opening):
        depth = 0
        for position in range(opening, len(source)):
            if source[position] == "(":
                depth += 1
            elif source[position] == ")":
                depth -= 1
                if depth == 0:
                    return position
        return -1

    def parse_if(position):
        found = re.match(r"(?P<indent>[ \t]*)if\s*\(", source[position:])
        if not found:
            return None
        line_start = source.rfind("\n", 0, position) + 1
        indent = source[line_start:position] + found.group("indent")
        opening = position + found.end() - 1
        close = matching_parenthesis(opening)
        if close < 0:
            return None
        brace = close + 1
        while brace < len(source) and source[brace].isspace():
            brace += 1
        if brace >= len(source) or source[brace] != "{":
            return None
        end = matching_brace(source, brace)
        if end < 0:
            return None
        return {
            "start": position, "indent": indent, "condition": source[opening + 1:close],
            "open": brace, "close": end,
        }

    def compact(condition):
        return " ".join(condition.strip().split())

    number = 0
    for outer_marker in re.finditer(r"(?m)^[ \t]*(?=if\s*\()", source):
        outer = parse_if(outer_marker.start())
        if outer is None:
            continue
        if re.match(r"\s*else\b", source[outer["close"] + 1:]):
            continue
        inner_start = outer["open"] + 1
        while inner_start < len(source) and source[inner_start].isspace():
            inner_start += 1
        inner = parse_if(inner_start)
        if inner is None or inner["close"] >= outer["close"]:
            continue
        if source[inner["close"] + 1:outer["close"]].strip():
            continue

        body = source[inner["open"] + 1:inner["close"]].rstrip(" \t")
        if not body.strip():
            continue
        if not body.endswith("\n"):
            body += "\n"
        dedent = ""
        if inner["indent"].startswith(outer["indent"]):
            dedent = inner["indent"][len(outer["indent"]):]
        if dedent:
            body = "".join(
                line[len(dedent):] if line.startswith(dedent) else line
                for line in body.splitlines(True)
            )
        combined = "(%s) && (%s)" % (compact(outer["condition"]), compact(inner["condition"]))
        positive = outer["indent"] + "if (" + combined + ") {" + body + outer["indent"] + "}\n"
        inverted = (
            outer["indent"] + "if (!(" + combined + ")) {\n" +
            outer["indent"] + "}\n" +
            outer["indent"] + "else {" + body + outer["indent"] + "}\n"
        )
        suffix = str(number)
        replacement_start = outer_marker.start()
        replacement_end = outer["close"] + 1
        if source.startswith("\r\n", replacement_end):
            replacement_end += 2
        elif source.startswith("\n", replacement_end):
            replacement_end += 1
        variants["nested-guard-conjunction-" + suffix] = source[:replacement_start] + positive + source[replacement_end:]
        variants["nested-guard-inverted-" + suffix] = source[:replacement_start] + inverted + source[replacement_end:]
        number += 1
        if number >= 5:
            break
    return variants


def inverted_empty_if_guards(source):
    """Offer inverted empty-if forms for positive single-block guards."""
    variants = {}
    header = re.compile(r"^(?P<indent>\s*)if \((?P<cond>[^\n]+?)\) \{[ \t]*$", re.M)
    for number, found in enumerate(header.finditer(source)):
        condition = found["cond"].strip()
        if "&&" in condition or "||" in condition:
            continue
        inverted = None
        for operator, replacement in (("!=", "=="), ("==", "!="), ("<=", ">"), (">=", "<"), ("<", ">="), (">", "<=")):
            if operator in condition:
                inverted = condition.replace(operator, replacement, 1)
                break
        if inverted is None:
            continue
        indent = found["indent"]
        position = found.end()
        depth = 1
        close_start = None
        close_end = None
        for line_match in re.finditer(r"^.*(?:\n|$)", source[position:], re.M):
            line = line_match.group(0)
            depth += line.count("{") - line.count("}")
            if depth == 0 and line == indent + "}\n":
                close_start = position + line_match.start()
                close_end = position + line_match.end()
                break
        if close_start is None:
            continue
        body = source[found.end():close_start]
        if body.startswith("\n"):
            body = body[1:]
        if not body.strip() or source[close_end:close_end + 5] == "else":
            continue
        replacement = (
            indent + "if (" + inverted + ") {\n" +
            indent + "}\n" +
            indent + "else {\n" +
            body +
            indent + "}\n"
        )
        changed = source[:found.start()] + replacement + source[close_end:]
        variants["inverted-empty-if-%d" % len(variants)] = changed
        if len(variants) >= 5:
            break
    return variants


def split_call_arguments(text):
    """Split a C argument list at top-level commas."""
    parts = []
    start = 0
    depth = 0
    for index, char in enumerate(text):
        if char in "([":
            depth += 1
        elif char in ")]":
            depth -= 1
        elif char == "," and depth == 0:
            parts.append(text[start:index].strip())
            start = index + 1
    parts.append(text[start:].strip())
    return parts


def extract_call(source, position, name):
    """Return (arguments, index-after-close) for a call whose name starts at position."""
    if not source.startswith(name, position):
        return None
    opening = position + len(name)
    if opening >= len(source) or source[opening] != "(":
        return None
    depth = 1
    for index in range(opening + 1, len(source)):
        char = source[index]
        if char == "(":
            depth += 1
        elif char == ")":
            depth -= 1
            if depth == 0:
                return source[opening + 1:index], index + 1
    return None


def sprintf_nested_format_calls(source):
    """Reclaim sprintf arguments Ghidra folded into multi-argument format calls.

    FUN_004a6370 takes one argument. In the oracle, later sprintf arguments are
    already on the stack while that one-argument call is made, so Ghidra often
    misreads those outer arguments as extra arguments to FUN_004a6370.
    """
    pattern = re.compile(r"(?m)^(?P<indent>[ 	]+)(?P<temp>[A-Za-z_]\w*) = FUN_004a63b0\(")
    changed = source
    replaced = False
    for _ in range(4):
        found = pattern.search(changed)
        if not found:
            break
        indent = found["indent"]
        temp = found["temp"]
        call1 = extract_call(changed, changed.find("FUN_004a63b0", found.start()), "FUN_004a63b0")
        if not call1:
            break
        copied_args, after_call1 = call1
        if after_call1 >= len(changed) or changed[after_call1] != ";":
            break
        second_start = after_call1 + 1
        prefix2 = chr(10) + indent + temp + " = "
        if not changed.startswith(prefix2, second_start):
            break
        name2 = second_start + len(prefix2)
        call2 = extract_call(changed, name2, "FUN_004a6370")
        if not call2:
            break
        format_args, after_call2 = call2
        if after_call2 >= len(changed) or changed[after_call2] != ";":
            break
        third_start = after_call2 + 1
        prefix3 = chr(10) + indent
        if not changed.startswith(prefix3, third_start):
            break
        name3 = third_start + len(prefix3)
        call3 = extract_call(changed, name3, "sprintf")
        if not call3:
            break
        sprintf_args, after_call3 = call3
        if after_call3 >= len(changed) or changed[after_call3] != ";":
            break
        nested = split_call_arguments(format_args)
        outer = split_call_arguments(sprintf_args)
        if len(nested) < 2 or not outer or nested[-1] != temp or outer[-1] != temp:
            break
        rebuilt = outer[:-1] + ["FUN_004a6370(%s)" % nested[0]] + nested[1:-1] + ["FUN_004a63b0(%s)" % copied_args]
        replacement = indent + "sprintf(" + ",".join(rebuilt) + ");"
        changed = changed[:found.start()] + replacement + changed[after_call3 + 1:]
        if len(re.findall(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(temp), changed)) == 1:
            declaration = re.compile((r"(?m)^\s*(?:undefined4|undefined \*|int|uint|char \*) %s;" % re.escape(temp)) + chr(10))
            changed = declaration.sub("", changed, count=1)
        replaced = True
    return {"sprintf-nested-format-calls": changed} if replaced else {}



def comparison_mask_ternaries(source):
    """Spell negated comparison bitmasks as the equivalent ternary choice."""
    variants = {}
    for number, found in enumerate(NEGATED_COMPARISON_MASK.finditer(source)):
        comparison = found["comparison"].strip()
        replacement = "(%s ? %s : 0)" % (comparison, found["mask"])
        changed = source[:found.start()] + replacement + source[found.end():]
        variants["comparison-mask-ternary-%d" % number] = changed
        if number >= 7:
            break
    return variants


INDEXED_CALL_HEAD = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
INDEXED_CALL_PRODUCT = re.compile(r"\s*\*\s*(?:0x[0-9a-fA-F]+|[0-9]+)")
INDEXED_CALL_KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof"}


def split_call_arguments(text):
    """Split a simple one-line C argument list at top-level commas."""
    if not text.strip():
        return []
    parts, start, depth = [], 0, 0
    for index, character in enumerate(text):
        if character in "([{":
            depth += 1
        elif character in ")]}":
            depth -= 1
        elif character == "," and depth == 0:
            parts.append(text[start:index].strip())
            start = index + 1
    parts.append(text[start:].strip())
    return parts


NESTED_CALL_PAIR = re.compile(
    r"(?m)^(?P<indent>[ \t]+)(?P<temp>[A-Za-z_]\w*) = (?P<inner>FUN_[0-9a-f]{8})\((?P<iargs>[^\n;]*)\);\n"
    r"(?P=indent)(?:(?P<outtemp>[A-Za-z_]\w*) = )?(?P<outer>FUN_[0-9a-f]{8})\((?P<oargs>[^\n;]*)\);"
)


def unprototyped_declaration(source, name):
    """Drop a fixed game-function prototype so a redistributed call can compile."""
    pattern = re.compile(r"(?m)^([A-Za-z_][A-Za-z0-9_ \*]*\b%s)\([^;{}]*\);" % re.escape(name))
    found = pattern.search(source)
    if found and "__fastcall" not in found.group(0):
        return source[:found.start()] + found.group(1) + "();" + source[found.end():]
    return source


def nested_call_argument_splits(source):
    """Redistribute flattened Ghidra arguments around a nested call result.

    Ghidra often turns outer-call arguments that were pushed before an inner
    call into extra parameters on that inner call.  Try each plausible split;
    the compiler check keeps only redistribution that matches the oracle shape.
    """
    variants = {}
    for pair_number, found in enumerate(NESTED_CALL_PAIR.finditer(source)):
        inner_args = split_call_arguments(found.group("iargs"))
        outer_args = found.group("oargs")
        temp = found.group("temp")
        if len(inner_args) < 2 or not re.search(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(temp), outer_args):
            continue
        for split in range(1, len(inner_args)):
            kept = inner_args[:split]
            moved = inner_args[split:]
            inner_call = "%s(%s)" % (found.group("inner"), ",".join(kept))
            replaced = re.sub(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(temp), inner_call, outer_args)
            if moved:
                replaced = replaced + "," + ",".join(moved)
            assignment = (found.group("outtemp") + " = ") if found.group("outtemp") else ""
            replacement = "%s%s%s(%s);" % (found.group("indent"), assignment, found.group("outer"), replaced)
            variant = source[:found.start()] + replacement + source[found.end():]
            variant = unprototyped_declaration(variant, found.group("inner"))
            variant = unprototyped_declaration(variant, found.group("outer"))
            variants["nested-call-split-%d-%d" % (pair_number, split)] = variant
        if pair_number >= 2:
            break
    return variants


def indexed_call_zeroes(source):
    """Add a folded-away zero to one call-led indexed multiplication at a time."""
    variants = {}
    number = 0
    for found in INDEXED_CALL_HEAD.finditer(source):
        if found.group(1) in INDEXED_CALL_KEYWORDS:
            continue
        opening = source.find("(", found.start(), found.end() + 1)
        if opening < 0:
            continue
        depth = 1
        position = opening + 1
        while position < len(source) and depth:
            if source[position] == "(":
                depth += 1
            elif source[position] == ")":
                depth -= 1
            position += 1
        if depth:
            continue
        close = position - 1
        product = INDEXED_CALL_PRODUCT.match(source, position)
        if not product:
            continue
        bracket = source.rfind("[", 0, found.start())
        if bracket < 0 or source.rfind("]", 0, found.start()) > bracket:
            continue
        changed = source[:found.start()] + "(" + source[found.start():close + 1] + " + 0)" + source[close + 1:]
        variants["indexed-call-zero-%d" % number] = changed
        number += 1
        if number >= 8:
            break
    return variants


def matching_brace(source, opening):
    depth = 0
    for position in range(opening, len(source)):
        if source[position] == "{":
            depth += 1
        elif source[position] == "}":
            depth -= 1
            if depth == 0:
                return position
    return -1


BRANCH_TEMP_DECLARATION = re.compile(r"(?m)^\s*(?:uint|int|undefined4) ((?:uVar|iVar)\d+);\n")


def merge_exclusive_branch_temporaries(source):
    """Merge temporaries whose uses are confined to opposite sides of an if/else."""
    variants = {}
    word = lambda name: re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))

    def without_declaration(text, name):
        return re.sub(r"(?m)^\s*(?:uint|int|undefined4) %s;\n" % re.escape(name), "", text, count=1)

    def merge(text, pairs):
        for unsigned, signed in pairs:
            text = without_declaration(text, unsigned)
            text = word(unsigned).sub(signed, text)
        return text

    for branch in re.finditer(r"(?m)^  if \([^\n]+\) \{\n", source):
        if_start = branch.start()
        if_open = source.find("{", branch.start(), branch.end())
        if_close = matching_brace(source, if_open)
        if if_close < 0:
            continue
        else_head = re.match(r"\n  else \{\n", source[if_close + 1:])
        if not else_head:
            continue
        else_open = if_close + 1 + else_head.group(0).index("{")
        else_close = matching_brace(source, else_open)
        if else_close < 0:
            continue
        before = source[:if_start]
        if_body = source[if_open + 1:if_close]
        else_body = source[else_open + 1:else_close]
        after = source[else_close + 1:]
        declarations = [found.group(1) for found in BRANCH_TEMP_DECLARATION.finditer(before)]
        unsigned_names = [name for name in declarations if name.startswith("uVar")]
        signed_names = [name for name in declarations if name.startswith("iVar")]
        eligible = []
        for unsigned in unsigned_names:
            if not word(unsigned).search(if_body) or word(unsigned).search(else_body) or word(unsigned).search(after):
                continue
            if word(unsigned).search(without_declaration(before, unsigned)):
                continue
            for signed in signed_names:
                if not word(signed).search(else_body) or word(signed).search(if_body) or word(signed).search(after):
                    continue
                if word(signed).search(without_declaration(before, signed)):
                    continue
                eligible.append((unsigned, signed))
        for number, pair in enumerate(eligible[:8]):
            variants["merge-branch-temp-%d-%s" % (number, pair[0])] = merge(source, [pair])
        combined = []
        used_signed = set()
        for unsigned in unsigned_names:
            pair = next((item for item in eligible if item[0] == unsigned and item[1] not in used_signed), None)
            if pair:
                combined.append(pair)
                used_signed.add(pair[1])
        if len(combined) > 1:
            variants["merge-branch-temps-all"] = merge(source, combined)
        if variants:
            break
    return variants


SWITCH_OPEN = re.compile(r"(?m)^( *)switch ?\(.*\) \{\n")
ENDS_CASE = re.compile(r"^\s*(?:break;|return\b.*;|goto \w+;|continue;)\s*$")


def final_case_breaks(source):
    """Restore the break Ghidra drops after a switch's last case.

    VC2 compiles that break to a jump past the dispatch table, so the oracle has
    an instruction the pseudocode lost.
    """
    lines = source.splitlines(keepends=True)
    changed = False
    for index in range(len(lines) - 1, -1, -1):
        found = SWITCH_OPEN.match(lines[index])
        if not found:
            continue
        indent = found.group(1)
        close = next((n for n in range(index + 1, len(lines)) if lines[n] == indent + "}\n"), None)
        if close is None or close == index + 1 or ENDS_CASE.match(lines[close - 1]):
            continue
        lines.insert(close, indent + "  break;\n")
        changed = True
    return {"final-case-break": "".join(lines)} if changed else {}


LOCAL_DECLARATION = re.compile(
    r"^(?P<indent> +)(?P<type>[A-Za-z_][\w ]*?[\w*])\s*\*?\s*(?P<name>local_(?P<offset>[0-9a-f]+))"
    r"\s*(?:\[(?P<size>0x[0-9a-f]+|\d+)\])?;\n$")
BYTE_TYPES = {"char", "undefined1", "undefined", "byte", "uchar", "unsigned char", "BYTE", "CHAR"}


def local_declarations(lines):
    """[(line index, match)] for Ghidra local_<offset> declarations at the top of the body."""
    found = []
    for index, line in enumerate(lines):
        match = LOCAL_DECLARATION.match(line)
        if match:
            found.append((index, match))
        elif found and line.strip() and not line.strip().endswith(";"):
            break
    return found


def split_array_merges(source):
    """Merge byte locals that Ghidra split off a char array back into the array.

    Ghidra names locals by frame offset, so local_6c [3] followed by local_69
    and then local_8 is one 0x64-byte buffer whose byte 3 was written on its own.
    """
    lines = source.splitlines(keepends=True)
    declared = local_declarations(lines)
    by_offset = sorted(((int(m["offset"], 16), index, m) for index, m in declared), reverse=True)
    variants = {}
    for position, (offset, index, found) in enumerate(by_offset):
        if found["size"] is None or found["type"] not in BYTE_TYPES:
            continue
        absorbed, end = [], 0
        for other_offset, other_index, other in by_offset[position + 1:]:
            if other["size"] is None and other["type"] in BYTE_TYPES:
                absorbed.append((other_offset, other_index, other["name"]))
                continue
            end = other_offset
            break
        if not absorbed:
            continue
        changed = list(lines)
        changed[index] = "%s%s %s [%d];\n" % (found["indent"], found["type"], found["name"], offset - end)
        for _, other_index, _ in absorbed:
            changed[other_index] = None
        text = "".join(line for line in changed if line is not None)
        for other_offset, _, name in absorbed:
            text = re.sub(r"\b%s\b" % name, "%s[%d]" % (found["name"], offset - other_offset), text)
        variants["split-array-" + found["name"]] = text
    return variants


ZERO_VALUE = r"(?:0|0x0|'\\0')"


def hoisted_zero_initialisers(source):
    """Move or copy one local's first zero store to the top of the body.

    The original often initialised counters at the start of the function; Ghidra
    sinks the store to the first use or folds it into a for header.
    """
    lines = source.splitlines(keepends=True)
    declared = local_declarations(lines)
    if not declared:
        return {}
    start = declared[-1][0] + 1
    while start < len(lines) and not lines[start].strip():
        start += 1
    if start >= len(lines):
        return {}
    indent = declared[0][1]["indent"]
    variants = {}
    for _, found in declared:
        name = found["name"]
        statement = re.compile(r"^ +%s = %s;\n$" % (name, ZERO_VALUE))
        header = re.compile(r"\bfor \(%s = %s;" % (name, ZERO_VALUE))
        for index in range(start, len(lines)):
            if statement.match(lines[index]):
                if index == start:
                    break
                changed = list(lines)
                del changed[index]
            elif header.search(lines[index]):
                changed = list(lines)
                changed[index] = header.sub("for (;", lines[index], count=1)
            else:
                continue
            changed.insert(start, "%s%s = 0;\n" % (indent, name))
            variants["hoist-init-" + name] = "".join(changed)
            copied = list(lines)
            copied.insert(start, "%s%s = 0;\n" % (indent, name))
            variants["copy-init-" + name] = "".join(copied)
            break
        if len(variants) >= 16:
            break
    return variants


RULES = (
    relational_comparison_zeroes,
    merge_exclusive_branch_temporaries,
    local_type_widths,
    reorder_local_declarations,
    frame_ordering_structs,
    loadstring_address_slots,
    final_case_breaks,
    split_array_merges,
    hoisted_zero_initialisers,
    volatile_single_use_locals,
    split_constant_address_locals,
    byte_minus_one_literals,
    byte_increments,
    narrowing_cast_removals,
    byte_pointer_casts,
    explicit_byte_value_casts,
    short_cast_sign_flips,
    multiplication_operand_swaps,
    comparison_operand_swaps,
    zero_added_comparison_operands,
    scalar_comparison_addressing,
    additive_operand_swaps,
    additive_unit_products,
    additive_constant_splits,
    even_product_factorisation,
    typed_table_indexing,
    adjacent_assignment_swaps,
    assigned_global_uses,
    zero_initialised_assignment_updates,
    merge_loop_initialisers,
    bounded_counter_loops,
    branching_global_toggles,
    type_creator_frames,
    duplicate_loop_initialiser,
    hoist_loop_initialisers,
    signed_local_scalars,
    signed_locals_and_externs,
    unsigned_byte_casts,
    parameter_sign_flips,
    parameter_width_widening,
    callee_parameter_widening,
    negative_range_comparisons,
    integer_boundary_comparisons,
    strict_integer_boundaries,
    remove_dead_result_returns,
    fold_call_result_adjustments,
    zero_indexed_global_operands,
    nonzero_byte_tests,
    nonzero_numeric_tests,
    zero_equality_tests,
    sparse_switch_chains,
    nested_guard_conjunctions,
    inverted_empty_if_guards,
    sprintf_nested_format_calls,
    final_switch_break,
    hoist_case_before_default,
    swap_adjacent_case_blocks,
    copy_propagated_global_reloads,
    inverse_global_constant_propagation,
    index_zeroed_global_writes,
    flip_global_copy_direction,
    empty_nonzero_guards,
    reverse_copy_chains,
    cache_global_addresses,
    move_cached_global_addresses,
    merge_byte_locals,
    merge_adjacent_byte_arrays,
    indexed_comparison_zeroes,
    scalar_comparison_zeroes,
    arithmetic_shapes,
    mask_equality_tests,
    comparison_mask_ternaries,
    indexed_call_zeroes,
    nested_call_argument_splits,
    byte_decrements,
    concat31_call_arguments,
    copy_propagated_zero_parameters,
    inline_single_use_call_results,
    cache_repeated_parameters,
    split_return_expressions,
    direct_return_constants,
    flatten_else_after_return,
    invert_if_else_branches,
    remove_empty_else_blocks,
    invert_if_without_else,
    flag_controlled_do_whiles,
    split_conjunction_guards,
    extern_sign_flips,
    local_array_sign_flips,
)


FUNCTION_HEAD = re.compile(r"(?m)^([A-Za-z_]\w*) (FUN_[0-9a-f]{8})\(([^)]*)\)(?=\n\s*\n?\{)")


def frame_allocation(code):
    """Bytes of stack frame allocated by a Visual C++ 2.0 frame prologue."""
    if len(code) >= 6 and code[:3] == b"\x55\x8b\xec":
        if len(code) >= 9 and code[3:5] == b"\x81\xec":
            return struct.unpack_from("<I", code, 5)[0]
        if code[3:5] == b"\x83\xec":
            return code[5]
    return 0


def object_frame_allocation(path, va):
    """Frame allocation for one cached object, or None when unavailable."""
    if not path.is_file():
        return None
    try:
        obj = match.CoffObject(path.read_bytes())
    except Exception:
        return None
    suffix = "_%08x" % va
    for symbol, section, start, end in obj.functions():
        if suffix in symbol["name"]:
            return frame_allocation(obj.sections[section["number"] - 1]["data"][start:end])
    return None


LOADSTRING_CALL = re.compile(
    r"^(?P<indent>\s*)LoadStringA\([^;\n]*,&(?P<data>_?DAT_[0-9a-f]{8})\s*,\s*0xff\);\s*$"
)
ORACLE_LOCAL_ADDRESS_COPY = re.compile(
    r"mov dword ptr \[ebp - (?:0x[0-9a-f]+|[0-9]+)\], (0x[0-9a-f]+)"
)
ADDRESS_TEMP_ASSIGNMENT = re.compile(
    r"^(?P<indent>\s*)(?P<name>[A-Za-z_]\w*) = \(int\)&(?P<data>_?DAT_[0-9a-f]{8});\s*$"
)


def oracle_loadstring_address_temps(source, instructions):
    """Interleave the address copies VC++ emits immediately after LoadStringA.

    Ghidra often drops these dead-looking copies even though they occupy real
    oracle stack slots. The oracle instruction stream tells us how many copies
    exist and which string buffer each one caches; the exact byte comparison
    decides which candidate naming order reproduces VC++'s local-slot order.
    """
    oracle_addresses = []
    for first, second in zip(instructions, instructions[1:]):
        if first[2] != "call dword ptr [0x7208a0]":
            continue
        found = ORACLE_LOCAL_ADDRESS_COPY.fullmatch(second[2])
        if found:
            oracle_addresses.append(int(found.group(1), 16))
    if not oracle_addresses:
        return {}

    lines = source.splitlines(True)
    loads = []
    for index, line in enumerate(lines):
        found = LOADSTRING_CALL.match(line)
        if found:
            loads.append((index, found.group("indent"), found.group("data")))
    if len(loads) < len(oracle_addresses):
        return {}
    pairs = []
    for number, address in enumerate(oracle_addresses):
        index, indent, data = loads[number]
        if int(data[-8:], 16) != address:
            return {}
        pairs.append((index, indent, data))

    already_interleaved = 0
    for index, _, data in pairs:
        following = lines[index + 1] if index + 1 < len(lines) else ""
        assigned = ADDRESS_TEMP_ASSIGNMENT.match(following)
        if assigned and assigned.group("data") == data:
            already_interleaved += 1
    if already_interleaved == len(pairs):
        return {}

    data_names = {data for _, _, data in pairs}
    removals = set()
    use_replacements = {}
    reusable_names = []
    for index, line in enumerate(lines):
        found = ADDRESS_TEMP_ASSIGNMENT.match(line)
        if not found or found.group("data") not in data_names:
            continue
        name = found.group("name")
        data = found.group("data")
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))
        if len(word.findall(source)) != 3:
            continue
        for use_index in range(index + 1, len(lines)):
            if "LoadStringA" in lines[use_index]:
                continue
            if word.search(lines[use_index]) and not ADDRESS_TEMP_ASSIGNMENT.match(lines[use_index]):
                removals.add(index)
                use_replacements[use_index] = word.sub("&" + data, lines[use_index], count=1)
                reusable_names.append(name)
                break

    normalised = []
    for index, line in enumerate(lines):
        if index in removals:
            continue
        normalised.append(use_replacements.get(index, line))
    lines = normalised

    loads = []
    for index, line in enumerate(lines):
        found = LOADSTRING_CALL.match(line)
        if found:
            loads.append((index, found.group("indent"), found.group("data")))
    if len(loads) < len(oracle_addresses):
        return {}
    pairs = []
    for number, address in enumerate(oracle_addresses):
        index, indent, data = loads[number]
        if int(data[-8:], 16) != address:
            return {}
        pairs.append((index, indent, data))

    def rewrite(names, remove_pad):
        work = lines[:]

        for number, (load_index, indent, data) in enumerate(pairs):
            name = names[number]
            next_same = len(work)
            for other_index, _, other_data in pairs[number + 1:]:
                if other_data == data:
                    next_same = other_index
                    break
            direct = re.compile(r"&%s\b" % re.escape(data))
            for use_index in range(load_index + 1, next_same):
                if "LoadStringA" in work[use_index] or ADDRESS_TEMP_ASSIGNMENT.match(work[use_index]):
                    continue
                if direct.search(work[use_index]):
                    work[use_index] = direct.sub(name, work[use_index], count=1)
                    break

        if remove_pad:
            needed = len(pairs) * 4
            filtered = []
            removed = 0
            for line in work:
                pad = re.match(r"^  undefined1 local_pad\[([0-9]+)\];\n$", line)
                if pad and removed < needed:
                    size = int(pad.group(1))
                    if removed + size <= needed:
                        removed += size
                        continue
                filtered.append(line)
            work = filtered

        load_positions = []
        for index, line in enumerate(work):
            if LOADSTRING_CALL.match(line):
                load_positions.append(index)
        if len(load_positions) < len(pairs):
            return None
        load_lines = {load_positions[number]: number for number in range(len(pairs))}
        inserted = []
        for index, line in enumerate(work):
            inserted.append(line)
            if index in load_lines:
                number = load_lines[index]
                inserted.append("%s%s = (int)&%s;\n" % (pairs[number][1], names[number], pairs[number][2]))
        work = inserted

        existing_declarations = set()
        for line in work:
            declaration = re.match(r"^  [A-Za-z_]\w*(?: [A-Za-z_]\w*)?[ *]+([A-Za-z_]\w*)(?:\[[^\]]+\])?;\s*$", line)
            if declaration:
                existing_declarations.add(declaration.group(1))
        missing = [name for name in names if name not in existing_declarations]
        if missing:
            opening = next((index for index, line in enumerate(work) if line == "{\n"), None)
            if opening is None:
                return None
            insert_at = opening + 1
            last_declaration = insert_at
            index = insert_at
            while index < len(work):
                line = work[index]
                if not line.strip():
                    index += 1
                    continue
                if LOCAL_DECLARATION_LINE.match(line):
                    last_declaration = index + 1
                    index += 1
                    continue
                break
            declarations = ["  int %s;\n" % name for name in missing]
            work = work[:last_declaration] + declarations + work[last_declaration:]
        return "".join(work)

    palettes = (
        ("late", ("ff", "ss", "cc", "cccc", "ccccc", "cccccc")),
        ("later", ("vv", "ff", "ss", "cc", "cccc", "ccccc")),
        ("middle", ("ii", "vv", "ff", "ss", "cc", "cccc")),
        ("early", ("pp", "mm", "jj", "ww", "gg", "tt")),
        ("early-middle", ("mm", "jj", "ww", "gg", "tt", "dd")),
    )
    count = len(pairs)
    variants = {}
    pad_present = re.search(r"(?m)^  undefined1 local_pad\[[0-9]+\];$", source) is not None
    pad_choices = (True, False) if pad_present else (False,)
    for remove_pad in pad_choices:
        for label, palette in palettes:
            if len(palette) < count:
                continue
            if reusable_names:
                names = [reusable_names[0]] + list(palette[:count - 1])
                suffix = "reuse-" + label
            else:
                names = list(palette[:count])
                suffix = label
            if len(set(names)) != len(names):
                continue
            changed = rewrite(names, remove_pad)
            if changed is not None and changed != source:
                key = "loadstring-address-temps-%s%s" % (suffix, "-keep-pad" if remove_pad is False and pad_present else "")
                variants[key] = changed
    return variants


def oracle_loadstring_temp_rotations(source):
    """Rotate cached string-address variable uses without changing declarations."""
    lines = source.splitlines(True)
    pairs = []
    for index, line in enumerate(lines[:-1]):
        load = LOADSTRING_CALL.match(line)
        assigned = ADDRESS_TEMP_ASSIGNMENT.match(lines[index + 1])
        if load and assigned and load.group("data") == assigned.group("data"):
            pairs.append((index, index + 1, assigned.group("name")))
    generated_names = {
        "ff", "ss", "cc", "cccc", "ccccc", "cccccc",
        "vv", "ii", "pp", "mm", "jj", "ww", "gg", "tt", "dd", "qq",
        "aa", "nn", "kk", "xx", "hh", "uu", "ee", "rr", "bb", "oo", "ll",
    }
    pairs = [pair for pair in pairs if pair[2] in generated_names]
    if len(pairs) < 2:
        return {}
    names = [name for _, _, name in pairs]
    if len(set(names)) != len(names):
        return {}
    for name in names:
        word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(name))
        if len(word.findall(source)) != 3:
            return {}

    variants = {}
    count = len(pairs)
    for rotation in range(1, count):
        rotated_names = names[-rotation:] + names[:-rotation]
        work = lines[:]
        for number, (load_index, assignment_index, old_name) in enumerate(pairs):
            new_name = rotated_names[number]
            assigned = ADDRESS_TEMP_ASSIGNMENT.match(work[assignment_index])
            work[assignment_index] = "%s%s = (int)&%s;%s" % (
                assigned.group("indent"), new_name, assigned.group("data"),
                "\n" if lines[assignment_index].endswith("\n") else "",
            )
            end = pairs[number + 1][0] if number + 1 < count else len(work)
            word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % re.escape(old_name))
            for use_index in range(assignment_index + 1, end):
                if "LoadStringA" in work[use_index] or ADDRESS_TEMP_ASSIGNMENT.match(work[use_index]):
                    continue
                if word.search(work[use_index]):
                    work[use_index] = word.sub(new_name, work[use_index])
        changed = "".join(work)
        if changed != source:
            variants["loadstring-temp-rotate-right-%d" % rotation] = changed
    return variants


ORACLE_STACK_CONSTANT = re.compile(
    r"mov dword ptr \[ebp - (0x[0-9a-f]+|[0-9]+)\], (-?(?:0x[0-9a-f]+|[0-9]+))"
)
NUMERIC_TOKEN = re.compile(r"(?<![A-Za-z0-9_])(0x[0-9a-fA-F]+|[0-9]+)(?![A-Za-z0-9_])")


def numeric_token_value(text):
    """Parse a decimal or hexadecimal C integer token."""
    try:
        return int(text, 0)
    except ValueError:
        return None


def consume_local_pad(lines, width):
    """Consume bytes from a top-of-function local_pad declaration, if present."""
    for index, line in enumerate(lines):
        found = re.fullmatch(r"  undefined1 local_pad\[([0-9]+)\];\n?", line)
        if not found:
            continue
        size = int(found.group(1))
        if size < width:
            return lines
        changed = lines[:]
        if size == width:
            del changed[index]
        else:
            ending = "\n" if line.endswith("\n") else ""
            changed[index] = "  undefined1 local_pad[%d];%s" % (size - width, ending)
        return changed
    return lines


def introduce_constant_scalar(source, name, literal, spans, replace_all):
    """Introduce an initialised scalar and rewrite selected literal occurrences."""
    opening = source.find("\n{\n")
    if opening < 0:
        return None
    body_at = opening + 3
    body = source[body_at:]
    pieces = []
    cursor = 0
    selected = spans if replace_all else spans[:1]
    for start, end in selected:
        pieces.append(body[cursor:start])
        pieces.append(name)
        cursor = end
    pieces.append(body[cursor:])
    changed = source[:body_at] + "".join(pieces)

    lines = changed.splitlines(True)
    lines = consume_local_pad(lines, 4)
    declarations = local_declaration_indices(lines)
    opening_index = next((index for index, line in enumerate(lines) if line == "{\n"), None)
    if opening_index is None:
        return None
    declaration_at = declarations[-1] + 1 if declarations else opening_index + 1
    lines.insert(declaration_at, "  int %s;\n" % name)

    statement_at = declaration_at + 1
    while statement_at < len(lines) and not lines[statement_at].strip():
        statement_at += 1
    lines.insert(statement_at, "  %s = %s;\n" % (name, literal))
    return "".join(lines)


def oracle_constant_scalar_bindings(source, instructions):
    """Reintroduce scalar constants whose oracle form is memory-backed."""
    constants = []
    for position, instruction in enumerate(instructions[:32]):
        found = ORACLE_STACK_CONSTANT.fullmatch(instruction[2])
        if not found:
            continue
        value = int(found.group(2), 0)
        if value < 2 or value > 0xffff:
            continue
        slot = int(found.group(1), 0)
        slot_pattern = re.compile(
            r"\[ebp - (?:%s|%d)\]" % (re.escape(hex(slot)), slot)
        )
        if not any(slot_pattern.search(later[2]) for later in instructions[position + 1:]):
            continue
        if all(existing[1] != value for existing in constants):
            constants.append((slot, value))
        if len(constants) >= 4:
            break
    if not constants:
        return {}

    opening = source.find("\n{\n")
    if opening < 0:
        return {}
    body = source[opening + 3:]
    variants = {}
    usable_names = [name for name in ("kk", "xx", "hh", "uu") if not re.search(r"\b%s\b" % name, source)]
    for number, (_, value) in enumerate(constants):
        matches = []
        for token in NUMERIC_TOKEN.finditer(body):
            if numeric_token_value(token.group(1)) == value:
                matches.append((token.start(), token.end(), token.group(1)))
        if not matches or number >= len(usable_names):
            continue
        name = usable_names[number]
        literal = matches[0][2]
        spans = [(start, end) for start, end, _ in matches]
        for mode in ("first", "all"):
            if mode == "all" and len(spans) == 1:
                continue
            changed = introduce_constant_scalar(source, name, literal, spans, mode == "all")
            if changed is not None and changed != source:
                variants["oracle-constant-scalar-%d-%s" % (number, mode)] = changed
        for occurrence, span in enumerate(spans[:2]):
            changed = introduce_constant_scalar(source, name, literal, [span], False)
            if changed is not None and changed != source:
                variants["oracle-constant-scalar-%d-at-%d" % (number, occurrence)] = changed

    if len(constants) > 1:
        changed = source
        used = []
        for number in reversed(range(min(len(constants), len(usable_names), 3))):
            value = constants[number][1]
            opening = changed.find("\n{\n")
            body = changed[opening + 3:]
            matches = [
                (token.start(), token.end(), token.group(1))
                for token in NUMERIC_TOKEN.finditer(body)
                if numeric_token_value(token.group(1)) == value
            ]
            if not matches:
                break
            name = usable_names[number]
            used.append(name)
            spans = [(start, end) for start, end, _ in matches]
            changed = introduce_constant_scalar(changed, name, matches[0][2], spans, True)
            if changed is None:
                break
        if changed and changed != source and len(used) > 1:
            variants["oracle-constant-scalars-all"] = changed
    return variants


def oracle_shape_variants(source, instructions, generated_alloc=None):
    """Variants inferred from oracle instructions rather than source text alone."""
    variants = oracle_loadstring_address_temps(source, instructions)
    variants.update(oracle_loadstring_temp_rotations(source))
    variants.update(oracle_constant_scalar_bindings(source, instructions))
    split_count = 0
    for first, second in zip(instructions, instructions[1:]):
        left = re.fullmatch(r"add (e[a-d]x|e[sb]p|e[sd]i), (0x[0-9a-f]+|\d+)", first[2])
        right = re.fullmatch(r"add (e[a-d]x|e[sb]p|e[sd]i), (0x[0-9a-f]+|\d+)", second[2])
        if not left or not right or left.group(1) != right.group(1):
            continue
        first_value = int(left.group(2), 0)
        second_value = int(right.group(2), 0)
        total = first_value + second_value
        spellings = {hex(total), str(total)}
        found_total = next((item for item in spellings if re.search(r"(?<![0-9A-Za-z_])%s(?![0-9A-Za-z_])" % re.escape(item), source)), None)
        if found_total is None:
            continue
        replacement = hex(first_value) + " + " + hex(second_value)
        total_pattern = r"(?<![0-9A-Za-z_])%s(?![0-9A-Za-z_])" % re.escape(found_total)
        changed = re.sub(total_pattern, replacement, source, count=1)
        variants["oracle-split-add-%d" % split_count] = changed
        total_match = re.search(total_pattern, source)
        if total_match and source[total_match.end():total_match.end() + 1] == ")" and "*)" in source[max(0, total_match.start() - 120):total_match.start()]:
            pointer_split = (source[:total_match.start()] + hex(first_value) + ") + " + hex(second_value) +
                             source[total_match.end() + 1:])
            variants["oracle-pointer-split-add-%d" % split_count] = pointer_split
        split_count += 1
        base_source = re.sub(r"(?<![0-9A-Za-z_])%s(?![0-9A-Za-z_])" % re.escape(found_total), hex(first_value), source, count=1)
        product = re.compile(r"\b(?:param|local)_\w+\s*\*\s*(?:0x[0-9a-f]+|[0-9]+)")
        for product_number, product_found in enumerate(product.finditer(base_source)):
            insert_at = product_found.end()
            attached = base_source[:insert_at] + " + " + hex(second_value) + base_source[insert_at:]
            variants["oracle-split-index-%d-%d" % (split_count, product_number)] = attached
        if split_count >= 3:
            break
    ret_words = 0
    for instruction in reversed(instructions):
        mnemonic = instruction[2]
        if mnemonic.startswith("ret"):
            if mnemonic != "ret":
                ret_words = int(mnemonic.split(None, 1)[1], 0) // 4
            break
    oracle_alloc = 0
    for instruction in instructions[:10]:
        found_alloc = re.fullmatch(r"sub esp, (0x[0-9a-f]+|\d+)", instruction[2])
        if found_alloc:
            oracle_alloc = int(found_alloc.group(1), 0)
            break
    if generated_alloc is not None and oracle_alloc != generated_alloc:
        body = source.find("\n{\n")
        existing_pad = re.search(r"(?m)^  undefined1 local_pad\[([0-9]+)\];\n", source)
        if oracle_alloc > generated_alloc:
            missing = oracle_alloc - generated_alloc
            pad = "  undefined1 local_pad[%d];\n\n" % missing
            if body >= 0 and missing > 0:
                variants["oracle-frame-pad"] = source[:body + 3] + pad + source[body + 3:]
                lines = source.splitlines(True)
                declarations = local_declaration_indices(lines)
                if declarations:
                    insert_at = declarations[-1] + 1
                    late_lines = lines[:]
                    late_lines.insert(insert_at, "  undefined1 local_pad[%d];\n" % missing)
                    variants["oracle-frame-pad-late"] = "".join(late_lines)
            if existing_pad:
                grown = int(existing_pad.group(1)) + missing
                variants["oracle-frame-pad-grow"] = source[:existing_pad.start(1)] + str(grown) + source[existing_pad.end(1):]
        elif existing_pad:
            excess = generated_alloc - oracle_alloc
            current = int(existing_pad.group(1))
            if current >= excess:
                shrunk = current - excess
                if shrunk:
                    variants["oracle-frame-pad-shrink"] = source[:existing_pad.start(1)] + str(shrunk) + source[existing_pad.end(1):]
                else:
                    variants["oracle-frame-pad-shrink"] = source[:existing_pad.start()] + source[existing_pad.end():]
    if ret_words:
        found = FUNCTION_HEAD.search(source)
        if found and "__stdcall" not in found.group(0):
            return_type, name, parameter_text = found.groups()
            if parameter_text.strip() in ("", "void"):
                parameters = []
            else:
                parameters = [item.strip() for item in parameter_text.split(",")]
            if len(parameters) <= ret_words:
                while len(parameters) < ret_words:
                    parameters.append("int param_%d" % (len(parameters) + 1))
                replacement = "%s __stdcall %s(%s)" % (return_type, name, ",".join(parameters))
                variants["stdcall-cleanup"] = source[:found.start()] + replacement + source[found.end():]
    return variants


def prioritise_variants(variants, diff):
    """Order variants by the first visible compiler-shape difference."""
    mismatch = [line for line in diff if line.startswith(("+", "-"))]
    text = "\n".join(mismatch[:24]).lower()

    def first_position(patterns):
        positions = []
        for pattern in patterns:
            if pattern.startswith("re:"):
                found = re.search(pattern[3:], text)
                positions.append(found.start() if found else -1)
            else:
                positions.append(text.find(pattern))
        present = [position for position in positions if position >= 0]
        if not present:
            return -1
        first = min(present)
        return text.rfind("\n", 0, first) + 1

    feature_groups = [
        (first_position((r"re:mov dword ptr \[ebp[^\n]*0x[0-9a-f]{6}",)), ("loadstring", "cache-global", "move-cached", "split-address", "volatile-local", "oracle-frame", "local-order", "local-pad")),
        (first_position(("sub esp",)), ("oracle-frame", "split-address", "volatile-local", "local-order", "local-pad", "local-type", "inline-call", "remove-dead")),
        (first_position((r"re:\bcmp\b",)), ("zero-add-comparison", "swap-comparison", "integer-boundary", "strict-boundary")),
        (first_position(("movsx", "movzx", "mov al", "test al")), ("extern-sign", "callee-width", "local-type", "unsigned-byte", "byte-pointer", "explicit-byte", "short-cast", "remove-narrow", "param-width", "param-sign", "byte-minus")),
        (first_position(("re:\\bj[a-z]+\\b",)), ("invert-", "nested-guard", "remove-empty", "flatten-", "split-conjunction", "direct-return", "case-", "final-switch", "integer-boundary", "nonzero-", "zero-equality", "swap-comparison")),
        (first_position(("imul",)), ("swap-multiply",)),
        (first_position((" xor eax", " inc ")), ("byte-increment",)),
        (first_position((" add ", " sub ", " lea ", " and ecx", " or eax", " dec eax")), ("byte-decrement", "concat-argument", "inline-call", "copy-zero", "oracle-split", "unit-product", "swap-add", "split-add", "arithmetic-", "global-use", "copy-prop", "cache-global", "move-cached", "zero-index")),
        (first_position((" call ",)), ("inline-call", "cache-param", "fold-call")),
        (first_position((" mov eax, dword ptr",)), ("swap-assignments", "reverse-copy", "flip-copy", "global-use", "copy-prop")),
    ]
    families = []
    for _, group in sorted((item for item in feature_groups if item[0] >= 0), key=lambda item: item[0]):
        families.extend(group)

    def rank(name):
        if name.startswith("loadstring"):
            return -1
        for position, family in enumerate(families):
            if name.startswith(family):
                return position
        return len(families) + 8

    ordered = sorted(variants.items(), key=lambda item: rank(item[0]))
    return dict(ordered)


def shape_variants(source):
    """All one-rule source variants; the byte matcher decides which are useful."""
    variants = {}
    for rule in RULES:
        variants.update(rule(source))
    return variants


def closest_targets(session, minimum=0.8, limit=0, start=0):
    """Closest-starter targets that do not yet have a source file."""
    done = match.defined_function_vas(match.source_files())
    scores = match.starter_scores()
    targets = []
    for va in session.game_functions():
        if va < start or va in done or va not in scores or scores[va] < minimum:
            continue
        targets.append((va, scores[va]))
    targets.sort(key=lambda item: (-item[1], item[0]))
    return targets[:limit] if limit else targets


def evaluate_variant_batch(session, candidates, jobs=1, batch_size=200):
    """Compile batches and return path -> (raw score, structural score, exact, error)."""
    paths = sorted(candidates)

    def evaluate(group):
        kind, _, report = session.evaluate_sources(group)
        if kind != "original":
            raise SystemExit("match_tune needs the original compiler; see docs/MATCHING.md")
        results = {}
        for path, entry in report.items():
            va = candidates[path]
            function = next((item for item in entry["functions"] if item["va"] == va), None)
            if entry["error"] or function is None:
                results[path] = (0.0, 0.0, False, (entry["error"] or "no function produced").splitlines()[0])
            else:
                shape_score = function.get("shape_score", function["score"])
                results[path] = (function["score"], shape_score, function["exact"], "; ".join(function["problems"][:2]) or None)
        return results

    groups = [paths[index:index + batch_size] for index in range(0, len(paths), batch_size)]
    results = {}
    if jobs <= 1 or len(groups) <= 1:
        for group in groups:
            results.update(evaluate(group))
        return results
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        for group_results in pool.map(evaluate, groups):
            results.update(group_results)
    return results


def variant_candidate_improvement(raw_score, shape_score, base_raw_score, base_shape_score):
    """Measure progress in either exact bytes or instruction structure."""
    return max(raw_score - base_raw_score, shape_score - base_shape_score)


def tune(session, targets, rounds=4, write_exact=True, max_variants=16, jobs=1, batch_size=200):
    """Greedily compose one-rule variants, keeping only compiler-proven improvements."""
    work = match.STARTERS / "tune-work"
    work.mkdir(parents=True, exist_ok=True)
    states = {}
    for va, score in targets:
        starter = match.STARTERS / ("fn_%08x.c" % va)
        if not starter.is_file():
            continue
        source = starter.read_text(encoding="utf-8")
        instructions = match.disassemble(match.oracle_extent(session.oracle, session.inventory, va), va)
        states[va] = {
            "source": source, "score": score, "shape_score": score,
            "initial_score": score, "initial_shape_score": score, "rules": [],
            "exact": False, "tried": {hashlib.sha1(source.encode()).hexdigest()},
            "instructions": instructions, "object_stem": "fn_%08x" % va,
        }
    exact = []
    baseline_candidates = {}
    for va, state in states.items():
        starter = (match.STARTERS / ("fn_%08x.c" % va)).resolve()
        baseline_candidates[starter] = va
    if baseline_candidates:
        baseline_results = evaluate_variant_batch(session, baseline_candidates, jobs=jobs, batch_size=batch_size)
        for path, (raw_score, shape_score, exact_now, error) in baseline_results.items():
            va = baseline_candidates[path]
            state = states[va]
            if error and raw_score == 0.0:
                continue
            state["score"] = raw_score
            state["shape_score"] = shape_score
            state["initial_score"] = raw_score
            state["initial_shape_score"] = shape_score
            if exact_now:
                state["exact"] = True
                exact.append(va)
                destination = match.SRC / ("fn_%08x.c" % va)
                if write_exact:
                    destination.write_text(state["source"], encoding="utf-8")
                    match.stamp(destination, "exact")
    for round_number in range(rounds):
        candidates, details = {}, {}
        for va, state in sorted(states.items()):
            if state["exact"]:
                continue
            made = 0
            object_path = match.OUT / "obj" / (state["object_stem"] + ".obj")
            generated_alloc = object_frame_allocation(object_path, va)
            variants = oracle_shape_variants(state["source"], state["instructions"], generated_alloc)
            variants.update(shape_variants(state["source"]))
            diff = []
            if object_path.is_file() and hasattr(session, "evaluate_object"):
                functions = session.evaluate_object(object_path.read_bytes())
                function = next((item for item in functions if item["va"] == va), None)
                if function:
                    diff = function["diff"]
            variants = prioritise_variants(variants, diff)
            for name, variant in variants.items():
                if made >= max_variants:
                    break
                digest = hashlib.sha1(variant.encode()).hexdigest()
                if digest in state["tried"]:
                    continue
                state["tried"].add(digest)
                path = (work / ("tune_%08x_%d_%d.c" % (va, round_number, made))).resolve()
                path.write_text(variant, encoding="utf-8")
                candidates[path] = va
                details[path] = (name, variant)
                made += 1
        if not candidates:
            break
        results = evaluate_variant_batch(session, candidates, jobs=jobs, batch_size=batch_size)
        grouped = {}
        for path, (raw_score, shape_score, exact_now, error) in results.items():
            if error and raw_score == 0.0:
                continue
            grouped.setdefault(candidates[path], []).append((exact_now, shape_score, raw_score, path, error))
        improved = 0
        for va, entries in sorted(grouped.items()):
            state = states[va]
            entries.sort(
                key=lambda entry: (
                    entry[0],
                    variant_candidate_improvement(entry[2], entry[1], state["score"], state["shape_score"]),
                    entry[2] + entry[1],
                ),
                reverse=True,
            )
            exact_now, shape_score, raw_score, path, error = entries[0]
            if not exact_now and variant_candidate_improvement(raw_score, shape_score, state["score"], state["shape_score"]) <= 0:
                continue
            name, variant = details[path]
            state["source"] = variant
            state["object_stem"] = path.stem
            state["score"] = raw_score
            state["shape_score"] = shape_score
            state["rules"].append(name)
            improved += 1
            if exact_now:
                state["exact"] = True
                exact.append(va)
                destination = match.SRC / ("fn_%08x.c" % va)
                if write_exact:
                    destination.write_text(variant, encoding="utf-8")
                    match.stamp(destination, "exact")
        for path in candidates:
            path.unlink(missing_ok=True)
        print("round %d: %d improved, %d exact, %d candidates" % (round_number + 1, improved, len(exact), len(candidates)))
        if not improved:
            break
    index_path = match.STARTERS / "index.json"
    index = json.loads(index_path.read_text(encoding="utf-8")) if index_path.is_file() and write_exact else {}
    improved_states = 0
    if write_exact:
        for va, state in sorted(states.items()):
            if state["shape_score"] == state["initial_shape_score"] and not state["exact"]:
                continue
            key = "%08x" % va
            starter = match.STARTERS / ("fn_%08x.c" % va)
            starter.write_text(state["source"], encoding="utf-8")
            entry = {
                "score": round(state["score"], 4),
                "shape_score": round(state["shape_score"], 4),
                "exact": state["exact"], "error": None,
            }
            if state["rules"]:
                entry["rules"] = state["rules"]
            index[key] = entry
            improved_states += 1
        index_path.write_text(json.dumps(index, indent=1, sort_keys=True), encoding="utf-8")
    return states, exact, improved_states


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*", help="specific virtual addresses to tune")
    parser.add_argument("--limit", type=int, default=0, help="only the closest N targets")
    parser.add_argument("--min-score", type=float, default=0.8, help="minimum starter score for queue mode")
    parser.add_argument("--rounds", type=int, default=4, help="maximum greedy composition rounds")
    parser.add_argument("--max-variants", type=int, default=16, help="maximum variants per function per round")
    parser.add_argument("--jobs", type=int, default=1, help="parallel compiler batches")
    parser.add_argument("--batch-size", type=int, default=200, help="sources per compiler batch")
    parser.add_argument("--no-write", action="store_true", help="score candidates without writing exact sources or starters")
    arguments = parser.parse_args(argv)
    session = match.Session()
    if arguments.va:
        scores = match.starter_scores()
        targets = [(match.parse_va(text), scores.get(match.parse_va(text), 0.0)) for text in arguments.va]
    else:
        targets = closest_targets(session, minimum=arguments.min_score, limit=arguments.limit)
    print("targets: %d" % len(targets))
    states, exact, improved = tune(session, targets, rounds=arguments.rounds,
                                   write_exact=not arguments.no_write,
                                   max_variants=arguments.max_variants,
                                   jobs=arguments.jobs,
                                   batch_size=arguments.batch_size)
    print("exact: %d; improved starters: %d" % (len(exact), improved))
    for va in exact:
        print("0x%08x EXACT  %s" % (va, "+".join(states[va]["rules"]) or "base"))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
