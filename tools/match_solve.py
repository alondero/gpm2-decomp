"""Line-targeted simultaneous-merge solver for byte matching.

Unlike monolithic single-edit hill climbing (which compiles dozens of whole-file
mutations per round and keeps only one winner), this solver:

1. Compiles the current source with /Zd (line numbers) and maps masked diffs
   to exact C source lines via tools/match_debug.attribute_lines().
2. Generates targeted, non-overlapping line-level patches ONLY for the lines
   that currently differ, guided by each line's oracle-vs-candidate diff.
3. Compiles all candidate patches in parallel across CPU cores.
4. Simultaneously merges ALL non-overlapping winning patches in a single round
   (bisecting automatically if any pair interacts), fixing many lines per round.
5. Hands 0-masked-difference results straight to the deterministic packed-struct
   / palette frame solver in tools/match_debug.solve_frame().

Usage:
    python tools/match_solve.py 0x523930 0x4523e0         # solve specific functions
    python tools/match_solve.py --auto --max-differences 60 --limit 50
    python tools/match_solve.py --partials                # attack all partial src/match files
    python tools/match_solve.py --roi --limit 25          # highest bytes/diff functions first

All addresses are virtual addresses.
"""
import argparse
import collections
import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_debug  # noqa: E402


# --------------------------------------------------------------------------
# Line-level patch representation and simultaneous merge
# --------------------------------------------------------------------------

class Patch:
    """Replace 1-based inclusive line range [start, end] with replacement text."""

    __slots__ = ("start", "end", "text", "name")

    def __init__(self, start, end, text, name):
        self.start = start
        self.end = end
        self.text = text
        self.name = name

    def overlaps(self, other):
        return not (self.end < other.start or other.end < self.start)


def apply_patches(lines, patches):
    """Apply a list of non-overlapping Patch objects to 0-indexed line list (keepends=True)."""
    ordered = sorted(patches, key=lambda p: p.start)
    out = []
    cursor = 1
    for patch in ordered:
        if patch.start > cursor:
            out.extend(lines[cursor - 1:patch.start - 1])
        out.append(patch.text)
        cursor = patch.end + 1
    if cursor <= len(lines):
        out.extend(lines[cursor - 1:])
    return "".join(out)


def select_non_overlapping(scored_patches):
    """Given [(improvement, patch), ...] best-first, greedily pick disjoint patches."""
    chosen = []
    for imp, patch in scored_patches:
        if any(patch.overlaps(existing) for existing in chosen):
            continue
        chosen.append(patch)
    return chosen


# --------------------------------------------------------------------------
# Targeted per-line patch generators
# --------------------------------------------------------------------------

CMP_OPS = ("==", "!=", "<=", ">=", "<", ">")
INV_OP = {"==": "==", "!=": "!=", "<": ">", ">": "<", "<=": ">=", ">=": "<="}

SIGN_CAST_SWAPS = (
    ("*(byte *)", "*(char *)"),
    ("*(char *)", "*(byte *)"),
    ("*(unsigned char *)", "*(char *)"),
    ("*(char *)", "*(unsigned char *)"),
    ("*(ushort *)", "*(short *)"),
    ("*(short *)", "*(ushort *)"),
    ("*(unsigned short *)", "*(short *)"),
    ("*(short *)", "*(unsigned short *)"),
    ("*(uint *)", "*(int *)"),
    ("*(int *)", "*(uint *)"),
    ("*(unsigned int *)", "*(int *)"),
    ("*(int *)", "*(unsigned int *)"),
    ("(uint)", "(int)"),
    ("(int)", "(uint)"),
    ("(byte)", "(char)"),
    ("(char)", "(byte)"),
    ("(ushort)", "(short)"),
    ("(short)", "(ushort)"),
    ("(unsigned char)", "(char)"),
    ("(unsigned short)", "(short)"),
)

DECL_SIGN_SWAPS = (
    (re.compile(r"\bunsigned char\b"), "char"),
    (re.compile(r"(?<!unsigned )\bchar\b"), "unsigned char"),
    (re.compile(r"\bbyte\b"), "char"),
    (re.compile(r"\bunsigned short\b"), "short"),
    (re.compile(r"(?<!unsigned )\bshort\b"), "unsigned short"),
    (re.compile(r"\bushort\b"), "short"),
    (re.compile(r"\bunsigned int\b"), "int"),
    (re.compile(r"(?<!unsigned )\bint\b"), "unsigned int"),
    (re.compile(r"\buint\b"), "int"),
    (re.compile(r"\bundefined1\b"), "char"),
    (re.compile(r"\bundefined2\b"), "short"),
    (re.compile(r"\bundefined4\b"), "int"),
)


def _find_matching_brace(lines, open_idx):
    depth = 0
    for idx in range(open_idx, len(lines)):
        depth += lines[idx].count("{") - lines[idx].count("}")
        if depth == 0:
            return idx
    return None


def _split_top_level(expr, op):
    """Split expr at the first top-level occurrence of binary operator op (not inside parens/brackets)."""
    depth_p = depth_b = 0
    i = 0
    n = len(expr)
    op_len = len(op)
    while i < n:
        ch = expr[i]
        if ch == "(":
            depth_p += 1
        elif ch == ")":
            depth_p -= 1
        elif ch == "[":
            depth_b += 1
        elif ch == "]":
            depth_b -= 1
        elif depth_p == 0 and depth_b == 0 and expr.startswith(op, i):
            # Avoid matching <= when looking for <, == when looking for =, != etc.
            prev = expr[i - 1] if i > 0 else " "
            nxt = expr[i + op_len] if i + op_len < n else " "
            if op in ("<", ">") and (prev in ("<", ">", "-") or nxt in ("=", "<", ">")):
                i += 1
                continue
            if op == "+" and (prev in ("+", "=") or nxt in ("+", "=")):
                i += 1
                continue
            return expr[:i].strip(), expr[i + op_len:].strip()
        i += 1
    return None


def _extract_balanced_parens(text, open_pos):
    depth = 0
    for i in range(open_pos, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    return None


def line_patches(lines, ln, diff_lines, max_per_line=14):
    """Generate targeted Patch objects for 1-based source line ln given its masked diff."""
    if not (1 <= ln <= len(lines)):
        return []
    raw = lines[ln - 1]
    stripped = raw.strip()
    if not stripped:
        return []
    nl = "\n" if raw.endswith("\n") else ""
    body_line = raw.rstrip("\r\n")
    minus = [d[2:].strip() for d in diff_lines if d.startswith("- ")]
    plus = [d[2:].strip() for d in diff_lines if d.startswith("+ ")]
    m_txt = "\n".join(minus)
    p_txt = "\n".join(plus)
    all_txt = m_txt + "\n" + p_txt

    patches = []
    seen = {raw}

    def add(start, end, text, name):
        if len(patches) >= max_per_line:
            return
        if text not in seen:
            seen.add(text)
            patches.append(Patch(start, end, text, name))

    # 1. Signedness / cast tweaks whenever movsx/movzx/and/xor appear in the diff
    if any(k in all_txt for k in ("movsx", "movzx", "and eax, 0xff", "and eax, 0xffff", "xor eax, eax", "sar ", "shr ", "cdq", "idiv", "div ")):
        for old, new in SIGN_CAST_SWAPS:
            if old in body_line:
                add(ln, ln, body_line.replace(old, new, 1) + nl, "cast:%s->%s" % (old, new))
        # Remove redundant (int) or (uint) cast on a deref
        for pat, rep, tag in (
            (r"\(int\)\s*(\*\((?:short|char|byte|ushort) \*\))", r"\1", "drop-int-cast"),
            (r"\(uint\)\s*(\*\((?:short|char|byte|ushort) \*\))", r"\1", "drop-uint-cast"),
            (r"\(\*\((?:short|char) \*\)", lambda m: "(int)" + m.group(0), "add-int-cast"),
        ):
            updated = re.sub(pat, rep, body_line, count=1)
            if updated != body_line:
                add(ln, ln, updated + nl, tag)

    # 2. Comparison & branch tweaks when cmp / test / jcc appear
    if any(k in all_txt for k in ("cmp ", "test ", "je ", "jne ", "jl ", "jle ", "jg ", "jge ", "ja ", "jae ", "jb ", "jbe ")):
        # Power-of-2 bit test: (x & MASK) != 0 <-> (x & MASK) == MASK
        m_bit = re.search(r"\(([^()]+?)\s*&\s*(0x[0-9a-fA-F]+|\d+)\)\s*!=\s*0", body_line)
        if m_bit:
            mask_val = int(m_bit.group(2), 0)
            if mask_val > 0 and (mask_val & (mask_val - 1)) == 0:
                rep = "(%s & %s) == %s" % (m_bit.group(1), m_bit.group(2), m_bit.group(2))
                add(ln, ln, body_line[:m_bit.start()] + rep + body_line[m_bit.end():] + nl, "bitmask-eq")
        m_bit2 = re.search(r"\(([^()]+?)\s*&\s*(0x[0-9a-fA-F]+|\d+)\)\s*==\s*(0x[0-9a-fA-F]+|\d+)", body_line)
        if m_bit2 and int(m_bit2.group(2), 0) == int(m_bit2.group(3), 0):
            rep = "(%s & %s) != 0" % (m_bit2.group(1), m_bit2.group(2))
            add(ln, ln, body_line[:m_bit2.start()] + rep + body_line[m_bit2.end():] + nl, "bitmask-ne0")

        # Inside if/while (...) condition OR for (init; cond; step) header — including && / || sub-clauses!
        cond_spans = []
        m_cond = re.search(r"\b(if|while)\s*\(", body_line)
        if m_cond:
            open_p = m_cond.end() - 1
            close_p = _extract_balanced_parens(body_line, open_p)
            if close_p is not None:
                cond_spans.append((open_p + 1, close_p))
        m_for = re.search(r"\bfor\s*\(", body_line)
        if m_for:
            open_p = m_for.end() - 1
            close_p = _extract_balanced_parens(body_line, open_p)
            if close_p is not None:
                # Split for(init; cond; step) at top-level semicolons
                hdr = body_line[open_p + 1:close_p]
                semis = []
                dp = db = 0
                for idx_c, ch in enumerate(hdr):
                    if ch == "(": dp += 1
                    elif ch == ")": dp -= 1
                    elif ch == "[": db += 1
                    elif ch == "]": db -= 1
                    elif ch == ";" and dp == 0 and db == 0:
                        semis.append(idx_c)
                if len(semis) == 2:
                    cond_spans.append((open_p + 1 + semis[0] + 1, open_p + 1 + semis[1]))
                    # Also try step: v = v + 1 -> v++, v = v + -1 -> v--
                    step_s = open_p + 1 + semis[1] + 1
                    step_txt = body_line[step_s:close_p].strip()
                    m_si = re.fullmatch(r"(\w+)\s*=\s*\1\s*\+\s*1", step_txt)
                    if m_si:
                        add(ln, ln, body_line[:step_s] + " " + m_si.group(1) + "++" + body_line[close_p:] + nl, "for-step-inc")
                    m_sd = re.fullmatch(r"(\w+)\s*=\s*\1\s*(?:\+\s*-1|-\s*1)", step_txt)
                    if m_sd:
                        add(ln, ln, body_line[:step_s] + " " + m_sd.group(1) + "--" + body_line[close_p:] + nl, "for-step-dec")

        # Extract atomic comparison clauses (splitting top-level && and ||)
        clauses = []
        for s_start, s_end in cond_spans:
            queue = [(s_start, s_end)]
            while queue:
                cs, ce = queue.pop(0)
                sub = body_line[cs:ce]
                # Trim whitespace and matching outer parens
                ltrim = len(sub) - len(sub.lstrip())
                rtrim = len(sub) - len(sub.rstrip())
                cs += ltrim
                ce -= rtrim
                sub = body_line[cs:ce]
                while sub.startswith("(") and _extract_balanced_parens(sub, 0) == len(sub) - 1:
                    cs += 1
                    ce -= 1
                    sub = body_line[cs:ce]
                    ltrim = len(sub) - len(sub.lstrip())
                    rtrim = len(sub) - len(sub.rstrip())
                    cs += ltrim
                    ce -= rtrim
                    sub = body_line[cs:ce]
                split_done = False
                for logic_op in ("&&", "||"):
                    parts = _split_top_level(sub, logic_op)
                    if parts:
                        # Find exact split offset
                        pos = sub.find(logic_op, len(parts[0]))
                        queue.append((cs, cs + pos))
                        queue.append((cs + pos + len(logic_op), ce))
                        split_done = True
                        break
                if not split_done and cs < ce:
                    clauses.append((cs, ce))

        for cs, ce in clauses:
            inner = body_line[cs:ce]
            prefix = body_line[:cs]
            suffix = body_line[ce:]
            for op in CMP_OPS:
                parts = _split_top_level(inner, op)
                if parts:
                    lhs, rhs = parts
                    if lhs and rhs:
                        add(ln, ln, "%s%s %s (%s + 0)%s%s" % (prefix, lhs, op, rhs, suffix, nl), "cmp-rhs+0")
                        add(ln, ln, "%s(%s + 0) %s %s%s%s" % (prefix, lhs, op, rhs, suffix, nl), "cmp-lhs+0")
                        add(ln, ln, "%s%s %s %s%s%s" % (prefix, rhs, INV_OP[op], lhs, suffix, nl), "cmp-swap")
                        if re.fullmatch(r"[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?", lhs):
                            add(ln, ln, "%s(&%s)[0] %s %s%s%s" % (prefix, lhs, op, rhs, suffix, nl), "cmp-addr-lhs")
                        if re.fullmatch(r"[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?", rhs):
                            add(ln, ln, "%s%s %s (&%s)[0]%s%s" % (prefix, lhs, op, rhs, suffix, nl), "cmp-addr-rhs")
                        if op == "<" and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", rhs):
                            add(ln, ln, "%s%s <= %d%s%s" % (prefix, lhs, int(rhs, 0) - 1, suffix, nl), "cmp-lt-to-le")
                        elif op == "<=" and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", rhs):
                            add(ln, ln, "%s%s < %d%s%s" % (prefix, lhs, int(rhs, 0) + 1, suffix, nl), "cmp-le-to-lt")
                        elif op == ">" and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", rhs):
                            add(ln, ln, "%s%s >= %d%s%s" % (prefix, lhs, int(rhs, 0) + 1, suffix, nl), "cmp-gt-to-ge")
                        elif op == ">=" and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", rhs):
                            add(ln, ln, "%s%s > %d%s%s" % (prefix, lhs, int(rhs, 0) - 1, suffix, nl), "cmp-ge-to-gt")
                        elif op == "<" and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", lhs):
                            add(ln, ln, "%s%s >= %d%s%s" % (prefix, rhs, int(lhs, 0) + 1, suffix, nl), "cmp-c-lt-to-ge")
                        elif op == ">" and re.fullmatch(r"-?(?:0x[0-9a-fA-F]+|\d+)", lhs):
                            add(ln, ln, "%s%s <= %d%s%s" % (prefix, rhs, int(lhs, 0) - 1, suffix, nl), "cmp-c-gt-to-le")
                        break

    # 3. Arithmetic / increment / shift-order / operand-order tweaks
    if any(k in all_txt for k in ("add ", "sub ", "inc ", "dec ", "lea ", "shl ", "sar ", "shr ", "imul ", "or ", "and ")):
        # x = x + 1; <-> x++;  and x = x + -1; <-> x--;
        m_inc = re.match(r"^([ \t]*)(.+?)\s*=\s*(.+?)\s*\+\s*1\s*;\s*$", body_line)
        if m_inc and m_inc.group(2).strip() == m_inc.group(3).strip():
            add(ln, ln, "%s(%s)++;%s" % (m_inc.group(1), m_inc.group(2).strip(), nl), "to-postinc")
            add(ln, ln, "%s%s += 1;%s" % (m_inc.group(1), m_inc.group(2).strip(), nl), "to-addeq1")
        m_dec = re.match(r"^([ \t]*)(.+?)\s*=\s*(.+?)\s*(?:\+\s*-1|-\s*1)\s*;\s*$", body_line)
        if m_dec and m_dec.group(2).strip() == m_dec.group(3).strip():
            add(ln, ln, "%s(%s)--;%s" % (m_dec.group(1), m_dec.group(2).strip(), nl), "to-postdec")
        # x = x OP y; <-> x OP= y;
        m_op = re.match(r"^([ \t]*)(.+?)\s*=\s*(.+?)\s*([+\-|&])\s*(.+?)\s*;\s*$", body_line)
        if m_op and m_op.group(2).strip() == m_op.group(3).strip():
            add(ln, ln, "%s%s %s= %s;%s" % (m_op.group(1), m_op.group(2).strip(), m_op.group(4), m_op.group(5), nl), "to-compound-op")
        # Remove or flip explicit + 0 weighting
        if "+ 0)" in body_line:
            add(ln, ln, body_line.replace("+ 0)", ")", 1) + nl, "drop-+0")
        # Nested-shift decomposition: rewrite x >> n as a chain of smaller
        # arithmetic shifts. VC2 folds the chain back to a single sar but the
        # altered expression tree can reorder two independent shift chains.
        # Unlocked FUN_00523930 case 4: (x >> 4) + (x >> 1) ordering.
        for sm in re.finditer(r">>\s*(\d+)\)", body_line):
            total = int(sm.group(1))
            if not (2 <= total <= 8):
                continue
            close = sm.end() - 1
            depth = 0
            start = -1
            for pos in range(close, -1, -1):
                ch = body_line[pos]
                if ch == ")":
                    depth += 1
                elif ch == "(":
                    depth -= 1
                    if depth == 0:
                        start = pos
                        break
            if start < 0:
                continue
            inner_full = body_line[start + 1:close]
            cut = inner_full.rfind(">>")
            if cut < 0:
                continue
            inner = inner_full[:cut].strip()
            if not inner or ">>" in inner:
                continue
            for split in ((2, total - 2), (1, total - 1), (total - 1, 1)):
                if split[1] < 1:
                    continue
                chain = "((%s >> %d) >> %d)" % (inner, split[0], split[1])
                add(ln, ln, body_line[:start] + chain + body_line[close + 1:] + nl, "shift-nest-%d-%d" % split)
            if total == 4:
                chain = "((((%s >> 1) >> 1) >> 1) >> 1)" % inner
                add(ln, ln, body_line[:start] + chain + body_line[close + 1:] + nl, "shift-nest-1111")
        # Swap shift amounts on same line if two shifts appear (e.g. (x >> 4) + (x >> 1))
        shifts = list(re.finditer(r">>\s*(\d+)", body_line))
        if len(shifts) == 1 and ln > 1 and ">>" in lines[ln - 2]:
            # Multi-line sum of two shifts: swap the two shift expressions across lines [ln-1, ln]
            prev_l = lines[ln - 2].rstrip("\r\n")
            s1 = re.search(r"\([^()]*>>\s*\d+\)", prev_l)
            s2 = re.search(r"\([^()]*>>\s*\d+\)", body_line)
            if s1 and s2:
                # Try dropping `+ 0` on line 2, or moving `+ 0` to line 1
                if "+ 0" in body_line:
                    add(ln - 1, ln, prev_l + "\n" + body_line.replace(" + 0", "") + nl, "shift-drop-+0")
                    new_prev = prev_l[:s1.start()] + "(" + s1.group(0) + " + 0)" + prev_l[s1.end():]
                    add(ln - 1, ln, new_prev + "\n" + body_line.replace(" + 0", "") + nl, "shift-move-+0")
                    swapped_prev = prev_l[:s1.start()] + s2.group(0) + prev_l[s1.end():]
                    swapped_cur = body_line[:s2.start()] + s1.group(0) + body_line[s2.end():]
                    add(ln - 1, ln, swapped_prev + "\n" + swapped_cur.replace(" + 0", "") + nl, "shift-swap-2line")
        # Swap a + b on assignment RHS
        m_asg = re.match(r"^([ \t]*[^=]+=\s*)(.+);\s*$", body_line)
        if m_asg:
            parts = _split_top_level(m_asg.group(2), "+")
            if parts and parts[0] and parts[1]:
                lhs_a, rhs_a = parts
                add(ln, ln, "%s%s + %s;%s" % (m_asg.group(1), rhs_a, lhs_a, nl), "add-swap")
                add(ln, ln, "%s(%s + 0) + %s;%s" % (m_asg.group(1), lhs_a, rhs_a, nl), "add-lhs+0")
                add(ln, ln, "%s%s + (%s + 0);%s" % (m_asg.group(1), lhs_a, rhs_a, nl), "add-rhs+0")
                add(ln, ln, "%s(%s * 1) + %s;%s" % (m_asg.group(1), lhs_a, rhs_a, nl), "add-lhs*1")
                add(ln, ln, "%s%s + (%s * 1);%s" % (m_asg.group(1), lhs_a, rhs_a, nl), "add-rhs*1")

    # 4. Dead jump / empty else / return-tail tweaks
    if "jmp " in all_txt:
        # Missing dead jmp after an if-block closing brace -> add empty else {}
        if minus and not plus and all("jmp " in m for m in minus):
            # Look for closing brace of if block on ln or ln+1
            if stripped == "}":
                indent = raw[:len(raw) - len(raw.lstrip())]
                add(ln, ln, "%s} else {}%s" % (indent, nl), "add-empty-else")
            elif stripped.startswith("if ") or stripped.startswith("if("):
                close_idx = _find_matching_brace(lines, ln - 1)
                if close_idx is not None and lines[close_idx].strip() == "}":
                    if close_idx + 1 >= len(lines) or not lines[close_idx + 1].strip().startswith("else"):
                        indent = lines[close_idx][:len(lines[close_idx]) - len(lines[close_idx].lstrip())]
                        add(close_idx + 1, close_idx + 1, "%s} else {}\n" % indent, "add-empty-else-after-if")
        # Extra jmp -> remove empty else {} or trailing return;
        if plus and not minus and all("jmp " in p for p in plus):
            if stripped == "return;":
                add(ln, ln, "", "drop-return")
            if "else {}" in body_line:
                add(ln, ln, body_line.replace("else {}", "").rstrip() + nl, "drop-empty-else")
        # Boolean return: return cond; <-> return (cond) ? 1 : 0; <-> if (cond) return 1; else return 0;
        m_ret = re.match(r"^([ \t]*)return\s+(.+);\s*$", body_line)
        if m_ret and any(op in m_ret.group(2) for op in ("==", "!=", "<", ">", "&&", "||")):
            ind, expr = m_ret.group(1), m_ret.group(2)
            add(ln, ln, "%sif (%s) return 1; else return 0;%s" % (ind, expr, nl), "ret-if-else-1-0")
            add(ln, ln, "%sif (!(%s)) return 0; else return 1;%s" % (ind, expr, nl), "ret-neg-if-else-0-1")
            add(ln, ln, "%sreturn (%s) ? 1 : 0;%s" % (ind, expr, nl), "ret-ternary-1-0")

    return patches


def declaration_sign_patches(lines, bad_lines, per_line, max_decls=12):
    """Generate targeted sign-flip patches ONLY for externs/locals referenced on sign-mismatch bad lines."""
    sign_vars = set()
    for ln in bad_lines:
        if ln <= 0 or ln > len(lines):
            continue
        diff_txt = "\n".join(per_line[ln]["diff"])
        if any(k in diff_txt for k in ("movsx", "movzx", "and eax, 0xff", "and eax, 0xffff", "xor eax, eax", "jg ", "jge ", "jl ", "jle ", "ja ", "jae ", "jb ", "jbe ")):
            sign_vars.update(re.findall(r"\b([A-Za-z_]\w+)\b", lines[ln - 1]))
    if not sign_vars:
        return []
    patches = []
    for idx, raw in enumerate(lines):
        if len(patches) >= max_decls:
            break
        s = raw.strip()
        if not s.endswith(";") or "(" in s or "=" in s:
            continue
        if not (s.startswith("extern ") or re.match(r"^(?:unsigned\s+|signed\s+)?(?:char|short|int|byte|ushort|uint|undefined[124])\b", s)):
            continue
        names = set(re.findall(r"\b([A-Za-z_]\w+)\b", s))
        hit = names & sign_vars
        if not hit:
            continue
        for pat, rep in DECL_SIGN_SWAPS:
            updated = pat.sub(rep, raw, count=1)
            if updated != raw:
                patches.append(Patch(idx + 1, idx + 1, updated, "decl-sign:%s" % next(iter(hit))))
                break
    return patches


# --------------------------------------------------------------------------
# Parallel evaluation & simultaneous-merge driver
# --------------------------------------------------------------------------

def evaluate_sources_fast(session, va, sources, work):
    """Compile and score candidate sources in parallel using fast_eval. Returns [result_or_None]."""
    work.mkdir(parents=True, exist_ok=True)
    paths = []
    for idx, text in enumerate(sources):
        path = work / ("solve_%08x_%04d.c" % (va, idx))
        path.write_text(text, encoding="utf-8")
        paths.append(path)
    prev = getattr(session, "fast_eval", False)
    session.fast_eval = True
    try:
        _, _, report = session.evaluate_sources(paths, cache="obj-solve")
    finally:
        session.fast_eval = prev
    out = []
    for path in paths:
        entry = report[path]
        fn = next((item for item in entry["functions"] if item["va"] == va), None)
        out.append(None if entry["error"] or fn is None else fn)
    return out


def rank_result(res):
    if res is None:
        return (1, 1 << 30, 0.0)
    return (0 if res["exact"] else 1, res["masked_differences"], -res["score"])


def solve_function(session, va, rounds=8, max_candidates=96, use_tune_fallback=True, log=print):
    """Run line-targeted simultaneous-merge solving on one function.

    Returns (best_source, best_result, initial_diffs, rules_applied).
    """
    path = match.find_source(va)
    starter = match.STARTERS / ("fn_%08x.c" % va)
    origin = path if path is not None else starter
    if not origin.is_file():
        return None, None, None, []
    source = origin.read_text(encoding="utf-8")
    work = match.OUT / "solve"
    work.mkdir(parents=True, exist_ok=True)

    base_res = evaluate_sources_fast(session, va, [source], work)[0]
    if base_res is None:
        return source, None, None, []
    best_source, best = source, base_res
    initial_diffs = base_res["masked_differences"]
    rules_applied = []
    seen_hashes = {hashlib.sha1(source.encode()).hexdigest()}

    for r in range(rounds):
        if best["exact"]:
            break
        if best["masked_differences"] == 0:
            break

        # 1. Attribute current differences to exact C source lines via /Zd
        probe_path = work / ("solve_%08x_cur.c" % va)
        probe_path.write_text(best_source, encoding="utf-8")
        data_zd, err = match_debug.compile_one(probe_path, ["/Zd"], "obj-solve-zd")
        if data_zd is None:
            break
        linked, target, name = match_debug.linked_function(session, data_zd, va)
        if linked is None:
            break
        rows = match_debug.line_table(data_zd, name)
        per_line, _ = match_debug.attribute_lines(linked, target, va, rows)
        bad_lines = sorted(ln for ln, info in per_line.items() if ln > 0 and (info["bad"] or info["diff"]))
        lines = best_source.splitlines(keepends=True)

        # 2. Build targeted line-level patches + declaration sign patches
        patches = []
        for ln in bad_lines:
            patches.extend(line_patches(lines, ln, per_line[ln]["diff"]))
        patches.extend(declaration_sign_patches(lines, bad_lines, per_line))

        # Deduplicate candidate texts
        cand_patches = []
        cand_texts = []
        for patch in patches:
            text = apply_patches(lines, [patch])
            h = hashlib.sha1(text.encode()).hexdigest()
            if h not in seen_hashes:
                seen_hashes.add(h)
                cand_patches.append(patch)
                cand_texts.append(text)
            if len(cand_texts) >= max_candidates:
                break

        # Whole-file compiler-shape rules are useful even when line patches exist:
        # several decisive rewrites (loop skeletons, branch inversion, temporary merging)
        # span multiple lines and initially look worse line-by-line.  Keep a bounded
        # sample in every round rather than using them only as a last-ditch fallback.
        extra_sources = []
        extra_names = []
        if use_tune_fallback and best["masked_differences"] <= 80:
            from tools import match_tune
            extra_limit = max(8, min(32, max_candidates // 3))
            for vname, vtext in match_tune.shape_variants(best_source).items():
                h = hashlib.sha1(vtext.encode()).hexdigest()
                if h not in seen_hashes:
                    seen_hashes.add(h)
                    extra_names.append(vname)
                    extra_sources.append(vtext)
                if len(extra_sources) >= extra_limit:
                    break

        all_texts = cand_texts + extra_sources
        if not all_texts:
            break

        # 3. Compile and score ALL candidates in parallel across CPU cores
        results = evaluate_sources_fast(session, va, all_texts, work)

        # Check for instant EXACT hit
        exact_idx = next((i for i, res in enumerate(results) if res is not None and res["exact"]), None)
        if exact_idx is not None:
            best_source, best = all_texts[exact_idx], results[exact_idx]
            tag = cand_patches[exact_idx].name if exact_idx < len(cand_patches) else extra_names[exact_idx - len(cand_patches)]
            rules_applied.append(tag)
            log("  round %d: EXACT via %s" % (r + 1, tag))
            break

        # Collect all strictly improving line patches
        winners = []
        for i, patch in enumerate(cand_patches):
            res = results[i]
            if res is not None and rank_result(res) < rank_result(best):
                imp = best["masked_differences"] - res["masked_differences"]
                winners.append((imp, res["score"] - best["score"], patch, res, cand_texts[i]))

        # Also check best extra (whole-file) variant
        best_extra = None
        for j, vname in enumerate(extra_names):
            res = results[len(cand_patches) + j]
            if res is not None and rank_result(res) < rank_result(best):
                if best_extra is None or rank_result(res) < rank_result(best_extra[0]):
                    best_extra = (res, extra_sources[j], vname)

        if not winners and best_extra is None:
            break

        # 4. SIMULTANEOUS MERGE of all non-overlapping winning line patches!
        if winners:
            winners.sort(key=lambda item: (item[0], item[1]), reverse=True)
            disjoint = select_non_overlapping([(w[0], w[2]) for w in winners])
            if len(disjoint) > 1:
                merged_text = apply_patches(lines, disjoint)
                merged_res = evaluate_sources_fast(session, va, [merged_text], work)[0]
                best_single_res = winners[0][3]
                if merged_res is not None and rank_result(merged_res) < rank_result(best_single_res):
                    best_source, best = merged_text, merged_res
                    rules_applied.extend(p.name for p in disjoint)
                    log("  round %d: merged %d patches -> %d diffs (byte %.1f%%)" % (
                        r + 1, len(disjoint), best["masked_differences"], 100 * best["score"]))
                    continue
                # Bisect fallback: try top half if full merge had an interaction
                half = disjoint[:max(2, len(disjoint) // 2)]
                half_text = apply_patches(lines, half)
                half_res = evaluate_sources_fast(session, va, [half_text], work)[0]
                if half_res is not None and rank_result(half_res) < rank_result(best_single_res):
                    best_source, best = half_text, half_res
                    rules_applied.extend(p.name for p in half)
                    log("  round %d: merged %d patches -> %d diffs (byte %.1f%%)" % (
                        r + 1, len(half), best["masked_differences"], 100 * best["score"]))
                    continue
            # Single best patch wins
            best_source, best = winners[0][4], winners[0][3]
            rules_applied.append(winners[0][2].name)
            log("  round %d: %s -> %d diffs (byte %.1f%%)" % (
                r + 1, winners[0][2].name, best["masked_differences"], 100 * best["score"]))
        elif best_extra is not None:
            best, best_source = best_extra[0], best_extra[1]
            rules_applied.append(best_extra[2])
            log("  round %d: %s -> %d diffs (byte %.1f%%)" % (
                r + 1, best_extra[2], best["masked_differences"], 100 * best["score"]))

    # 5. If masked differences reached 0, invoke deterministic struct/palette frame solver!
    if best is not None and not best["exact"] and best["masked_differences"] == 0:
        solved, exact = match_debug.solve_frame(session, best_source, va, log=lambda msg: log("  frame: " + msg))
        if exact:
            best_source = solved
            best = dict(best, exact=True, score=1.0)
            rules_applied.append("solve_frame")

    return best_source, best, initial_diffs, rules_applied


def save_result(va, best_source, best, initial_diffs, update_partials=False):
    """Persist EXACT matches to src/match, and improved starters (or partials) in place."""
    path = match.find_source(va)
    starter = match.STARTERS / ("fn_%08x.c" % va)
    if best is None:
        return "error"
    if best["exact"]:
        destination = path or (match.SRC / ("fn_%08x.c" % va))
        destination.write_text(best_source, encoding="utf-8")
        match.stamp(destination, "exact")
        return "EXACT"
    improved = initial_diffs is not None and best["masked_differences"] < initial_diffs
    if path is None and improved:
        starter.write_text(best_source, encoding="utf-8")
        index_path = match.STARTERS / "index.json"
        if index_path.is_file():
            index = json.loads(index_path.read_text(encoding="utf-8"))
            entry = index.setdefault("%08x" % va, {"exact": False, "error": None})
            entry.update(score=round(best["score"], 4), masked=round(best["masked_score"], 4),
                         masked_differences=best["masked_differences"])
            index_path.write_text(json.dumps(index, indent=1, sort_keys=True), encoding="utf-8")
        return "starter %d -> %d diffs" % (initial_diffs, best["masked_differences"])
    if path is not None and update_partials and improved:
        path.write_text(best_source, encoding="utf-8")
        match.stamp(path, "partial (masked %.1f%%, %d differ)" % (100 * best["masked_score"], best["masked_differences"]))
        return "partial %d -> %d diffs" % (initial_diffs, best["masked_differences"])
    return "%d diffs (unchanged)" % best["masked_differences"]


def select_targets(session, arguments):
    if arguments.va:
        return [match.parse_va(text) for text in arguments.va]
    done_exact = set()
    partial_vas = []
    for p in match.source_files():
        st = match.read_stamp(p)
        vas = match.defined_function_vas([p])
        if st == "exact":
            done_exact |= vas
        elif st == "partial":
            partial_vas.extend((match.stamped_differences(p) or 999999, va) for va in vas)
    if arguments.partials:
        targets = [va for _, va in sorted(set(partial_vas))]
        return targets[:arguments.limit] if arguments.limit else targets
    done_any = match.defined_function_vas(match.source_files())
    idx = match.starter_index()
    rem = []
    for va in session.game_functions():
        if va in done_any or va not in idx:
            continue
        entry = idx[va]
        diffs = entry.get("masked_differences")
        if diffs is None or diffs > arguments.max_differences:
            continue
        size = len(match.oracle_extent(session.oracle, session.inventory, va))
        rem.append((va, size, diffs))
    if arguments.roi:
        rem.sort(key=lambda item: (-(item[1] / max(1, item[2])), -item[1]))
    else:
        rem.sort(key=lambda item: (item[2], -item[1]))
    targets = [va for va, _, _ in rem]
    return targets[:arguments.limit] if arguments.limit else targets


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*")
    parser.add_argument("--auto", action="store_true", help="run across unmatched starters up to --max-differences")
    parser.add_argument("--roi", action="store_true", help="order targets by highest bytes/diff first")
    parser.add_argument("--partials", action="store_true", help="run on partial src/match files")
    parser.add_argument("--update-partials", action="store_true", help="write strictly improved partial files back to src/match")
    parser.add_argument("--max-differences", type=int, default=80)
    parser.add_argument("--limit", type=int, default=0)
    parser.add_argument("--rounds", type=int, default=6)
    parser.add_argument("--max-candidates", type=int, default=96)
    parser.add_argument("--no-tune-fallback", action="store_true")
    arguments = parser.parse_args(argv)

    session = match.Session()
    targets = select_targets(session, arguments)
    print("%d targets" % len(targets), flush=True)
    exact_count = 0
    improved_count = 0
    total_saved = 0
    for va in targets:
        size = len(match.oracle_extent(session.oracle, session.inventory, va))
        verbose = bool(arguments.va)
        best_src, best, init_d, rules = solve_function(
            session, va, rounds=arguments.rounds, max_candidates=arguments.max_candidates,
            use_tune_fallback=not arguments.no_tune_fallback,
            log=(lambda msg: print(msg, flush=True)) if verbose else (lambda *_: None),
        )
        outcome = save_result(va, best_src, best, init_d, update_partials=arguments.update_partials)
        if outcome == "EXACT":
            exact_count += 1
        if best is not None and init_d is not None and best["masked_differences"] < init_d:
            improved_count += 1
            total_saved += init_d - best["masked_differences"]
        print("0x%08x (%5d B)  %s%s" % (va, size, outcome, ("  [%s]" % ", ".join(rules[:4])) if rules else ""), flush=True)
    print("summary: %d EXACT, %d improved, %d masked instruction diffs eliminated" % (
        exact_count, improved_count, total_saved))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
