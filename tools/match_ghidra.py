"""Turn Ghidra pseudocode into compilable starter C, score it, and keep exact matches.

Ghidra's pseudocode is close to the original source for this unoptimised
build, but it does not compile as written. This tool converts it for Visual
C++ 2.0: it supplies Ghidra's type names, declares globals with the width the
oracle's instructions use, declares callees from their own pseudocode, and
rewrites Ghidra-only syntax. Every candidate is compiled and compared by
``tools/match.py``; the compiler is the judge, so several variants are tried
and the best one wins.

* An EXACT candidate is written to ``src/match/fn_<va>.c`` stamped exact.
* Every other candidate that compiles is kept as a scored starter in
  ``build/match/starters/``. ``python tools/match.py new`` starts from it, and
  ``python tools/match.py next --closest`` lists functions whose starters are
  nearest to exact first.

Addresses are virtual addresses. Commands::

    python tools/match_ghidra.py                 # every function with no source yet
    python tools/match_ghidra.py 0x4d5190 ...    # specific functions, with diagnostics
    python tools/match_ghidra.py --measure       # score against already-exact functions (writes nothing to src/match)
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match

STARTERS = match.STARTERS
INDEX = STARTERS / "index.json"

PRELUDE = """#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef double undefined6;
typedef unsigned char byte;
typedef unsigned int uint3;
typedef int int3;
typedef double undefined8;
typedef double longlong;
typedef double ulonglong;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef double float10;
typedef char bool;
typedef int code();
#define true 1
#define false 0
#define CONCAT11(a, b) ((unsigned short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (unsigned short)(b))
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffffff))
#define CONCAT21(a, b) (((unsigned int)(unsigned short)(a) << 8) | (unsigned char)(b))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (unsigned short)(b))
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0
"""

# C runtime functions that return a floating-point value; the rest are declared int.
FLOAT_RUNTIME = {"atof", "sqrt", "sin", "cos", "tan", "atan", "atan2", "pow", "floor", "ceil", "fabs", "log", "log10", "exp", "strtod", "fmod", "asin", "acos"}
WINDOWS_TYPES_KEEP = re.compile(r"^(H[A-Z]+|LP\w+|[A-Z][A-Z0-9_]+)$")
GLOBAL = re.compile(r"\b(_?DAT_[0-9a-f]{8}|PTR_\w+_[0-9a-f]{8}|s_\w*_[0-9a-f]{8}|u_\w*_[0-9a-f]{8}|PTR_[0-9a-f]{8})\b")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
GHIDRA_REGISTERS = re.compile(r"\b(in_\w+|unaff_\w+|extraout_\w+|in_stack_[0-9a-f]+)\b")
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case", "goto"}


def pseudocode_path(va):
    return match.PSEUDOCODE / ("fn_%x.c" % va)


def read_pseudocode(va):
    path = pseudocode_path(va)
    if not path.is_file():
        return None
    text = path.read_text(encoding="utf-8", errors="replace")
    return re.sub(r"^/\* UNVALIDATED GHIDRA PSEUDOCODE[^\n]*\*/\n", "", text).strip() + "\n"


def signature(text):
    """The function head of a pseudocode text: everything before the first opening brace."""
    head = text.split("{", 1)[0]
    head = re.sub(r"/\*.*?\*/", "", head, flags=re.S)
    return " ".join(head.split())


class SignatureTable:
    """Prototypes of game functions: proven exact C definitions first, then Ghidra pseudocode."""

    def __init__(self, session):
        self.session = session
        self.cache = {}

    def _exact_prototype(self, va):
        path = match.SRC / ("fn_%08x.c" % va)
        if not path.is_file():
            return None
        text = path.read_text(encoding="utf-8", errors="replace")
        if match.read_stamp(path) != "exact":
            return None
        found = re.search(
            r"(?m)^([A-Za-z_][\w\s\*]*?\b(?:__stdcall\s+|__fastcall\s+|__cdecl\s+)?\w+_%08x\s*\([^;{]*\))\s*\{" % va,
            text, re.I,
        )
        if not found:
            return None
        head = " ".join(found.group(1).split())
        # Ensure the declared name is FUN_<va> so Ghidra callers match it.
        head = re.sub(r"\b\w+_%08x\b" % va, "FUN_%08x" % va, head, flags=re.I)
        # Skip signatures that rely on custom typedefs not in PRELUDE.
        if re.search(r"\b(?:struct|union)\s+\w+", head):
            return None
        return clean_head(head) + ";"

    def prototype(self, va):
        if va not in self.cache:
            proven = self._exact_prototype(va)
            if proven:
                self.cache[va] = proven
            else:
                text = read_pseudocode(va)
                self.cache[va] = clean_head(signature(text)) + ";" if text else "int FUN_%08x();" % va
        return self.cache[va]


def clean_head(head):
    head = head.replace("__thiscall", "__fastcall").replace("__cdecl ", "")
    # A callee Ghidra typed void may still have its result used by a caller;
    # declaring int changes no code at call sites that ignore the result.
    head = re.sub(r"^void\s+(?!\*)", "int ", head)
    head = re.sub(r"\(\s*void\s*\)", "(void)", head)
    # Ghidra writes `type *param_1`; parameter names stay so the prototype is valid C.
    return head


def prototype_for_call_arity(prototype, arity):
    """Use an unprototyped game-function declaration when Ghidra invented trailing parameters."""
    opening = prototype.find("(")
    closing = prototype.rfind(")")
    if opening < 0 or closing < opening:
        return prototype
    text = prototype[opening + 1:closing].strip()
    if not text or text == "void":
        formal_count = 0
    else:
        depth = 0
        commas = 0
        for character in text:
            if character == "(":
                depth += 1
            elif character == ")":
                depth -= 1
            elif character == "," and depth == 0:
                commas += 1
        formal_count = commas + 1
    if formal_count <= arity or "__fastcall" in prototype:
        return prototype
    return prototype[:opening].strip() + "();"


def runtime_names(session):
    """Names imported from the C runtime DLL; every other import is a Windows API."""
    if not hasattr(session, "_runtime_names"):
        session._runtime_names = {entry["name"] for library in session.oracle.image.imports()
                                  if (library.get("dll") or library.get("name") or "").upper().startswith("MSVCRT")
                                  for entry in library["entries"] if "name" in entry}
    return session._runtime_names


def call_modes(session, va):
    """How this oracle function calls each import: 'thunk' (call into .text) or 'pointer' (call [import slot])."""
    code = match.oracle_extent(session.oracle, session.inventory, va)
    modes = {}
    lines = match.disassemble(code, va)
    for index, (_, _, text) in enumerate(lines):
        found = re.fullmatch(r"call (0x[0-9a-f]+)", text)
        if found and int(found[1], 16) in session.oracle.thunk_names:
            cleanup = index + 1 < len(lines) and lines[index + 1][2].startswith("add esp, ")
            modes.setdefault(session.oracle.thunk_names[int(found[1], 16)], "cdecl" if cleanup else "thunk")
        found = re.fullmatch(r"call dword ptr \[(0x[0-9a-f]+)\]", text)
        if found and int(found[1], 16) in session.oracle.import_names:
            modes.setdefault(session.oracle.import_names[int(found[1], 16)], "pointer")
    return modes


def call_arity(body, name):
    """Smallest argument count used at any call to name, counting top-level commas.

    Ghidra sometimes pads one call with invented trailing values while another
    call exposes the unprototyped callee's real, smaller arity. Use the small
    shape: a fixed wide prototype is what produces C2198 errors in MSVC 2.0.
    """
    counts = []
    for found in re.finditer(r"\b%s\s*\(" % re.escape(name), body):
        depth, count, position, seen = 1, 0, found.end(), False
        while position < len(body) and depth:
            character = body[position]
            if character == "(":
                depth += 1
            elif character == ")":
                depth -= 1
            elif character == "," and depth == 1:
                count += 1
            elif not character.isspace() and depth >= 1:
                seen = True
            position += 1
        counts.append(count + 1 if seen else 0)
    return min(counts) if counts else 0


PARTIAL_ACCESS = re.compile(r"\b([A-Za-z_]\w*)\._(\d+)_([124])_")
PARTIAL_TYPES = {"1": "unsigned char", "2": "unsigned short", "4": "unsigned int"}
RAM_NAME = re.compile(r"\b(?:[a-z]{1,3}Ram|ram0x)([0-9a-f]{8})\b")
FUNCTION_VALUE = re.compile(r"(?<![&\w])(?<!\(void \*\))\b(FUN_[0-9a-f]{8})\b(?!\s*\()")
LABEL_BEFORE_CLOSE = re.compile(r"(?m)^([ \t]*(?:case [^\n]+?|\w+):)[ \t]*\n([ \t]*\})")
ODD_STRING_LABEL = re.compile(r"\b([su])_(?![\w]*_[0-9a-f]{8}\b)[^\s,;]*?_([0-9a-f]{8})(?![0-9a-f])")
# Type names that WIN32_LEAN_AND_MEAN or Visual C++ 2.0's headers leave out, declared only when used.
EXTRA_TYPES = {
    "time_t": "#include <time.h>", "FILE": "#include <stdio.h>",
    "SIZE_T": "typedef unsigned long SIZE_T;", "INT_PTR": "typedef int INT_PTR;", "UINT_PTR": "typedef unsigned int UINT_PTR;",
    "LONG_PTR": "typedef long LONG_PTR;", "ULONG_PTR": "typedef unsigned long ULONG_PTR;", "DWORD_PTR": "typedef unsigned long DWORD_PTR;",
    "HDROP": "typedef HANDLE HDROP;", "MCIERROR": "typedef DWORD MCIERROR;", "MCIDEVICEID": "typedef UINT MCIDEVICEID;",
    "HDDEDATA": "typedef void *HDDEDATA;", "HSZ": "typedef void *HSZ;", "HCONV": "typedef void *HCONV;", "HCONVLIST": "typedef void *HCONVLIST;",
}


def normalise_body(body):
    """Rewrite Ghidra-only syntax into C that Visual C++ 2.0 accepts, without changing what it computes."""
    body = PARTIAL_ACCESS.sub(lambda m: "(*(%s *)((char *)&%s + %s))" % (PARTIAL_TYPES[m[3]], m[1], m[2]), body)
    body = RAM_NAME.sub(r"DAT_\1", body)
    body = ODD_STRING_LABEL.sub(r"\1_str_\2", body)
    body = re.sub(r"\(\s*ulonglong\s*\)", "(unsigned int)", body)
    body = re.sub(r"\(\s*longlong\s*\)", "(int)", body)
    body = re.sub(r"\(\s*(?:unsigned\s+|signed\s+)?(?:char|short|int|byte|undefined[124]?)\s*\[\s*\d+\s*\]\s*\)", "(void *)", body)
    body = re.sub(r"\bbuiltin_strncpy\s*\(", "strncpy(", body)
    body = re.sub(r"(?<!_)\bftol\s*\(", "_ftol(", body)
    body = FUNCTION_VALUE.sub(r"(void *)\1", body)
    body = LABEL_BEFORE_CLOSE.sub(r"\1 ;\n\2", body)
    return body


REP_MOVS_LOOP = re.compile(
    r"(?P<indent>[ \t]+)(?P<v1>\w+)\s*=\s*(?P<e1>[^;]+?);\s*\n"
    r"[ \t]+(?P<v2>\w+)\s*=\s*(?P<e2>[^;]+?);\s*\n"
    r"[ \t]+for\s*\(\s*(?P<cnt>\w+)\s*=\s*(?P<num>0x[0-9a-fA-F]+|\d+);\s*(?P=cnt)\s*!=\s*0;\s*(?P=cnt)\s*=\s*(?P=cnt)\s*\+\s*-1\)\s*\{\s*\n"
    r"[ \t]+\*(?P<dst>\w+)\s*=\s*\*(?P<src>\w+);\s*\n"
    r"[ \t]+(?P<inc1>\w+)\s*=\s*(?P=inc1)\s*\+\s*1;\s*\n"
    r"[ \t]+(?P<inc2>\w+)\s*=\s*(?P=inc2)\s*\+\s*1;\s*\n"
    r"[ \t]+\}"
    r"(?P<tail>(?:\s*\n[ \t]+\*\((?:undefined2|short|ushort|unsigned short)\s*\*\)(?P=dst)\s*=\s*\*(?:\((?:undefined2|short|ushort|unsigned short)\s*\*\)|\(short\)\*)(?P=src);)?"
    r"(?:\s*\n[ \t]+\*\((?:undefined1|char|byte|unsigned char)\s*\*\)(?P=dst)\s*=\s*\*(?:\((?:undefined1|char|byte|unsigned char)\s*\*\))(?P=src);|"
    r"\s*\n[ \t]+(?P=dst)\[2\]\s*=\s*(?P=src)\[2\];)?)"
)


def collapse_rep_movs(body):
    """Replace Ghidra's expanded rep-movsd copy loops with VC2 packed-struct assignments.

    Returns (rewritten_body, set_of_copy_byte_sizes).
    """
    copy_sizes = set()
    maybe_dead = set()

    def replace(m):
        v1, e1, v2, e2 = m.group("v1"), m.group("e1"), m.group("v2"), m.group("e2")
        dst, src = m.group("dst"), m.group("src")
        if {v1, v2} != {dst, src} or {m.group("inc1"), m.group("inc2")} != {dst, src}:
            return m.group(0)
        src_expr = e1 if v1 == src else e2
        dst_expr = e1 if v1 == dst else e2
        total = int(m.group("num"), 0) * 4
        tail = m.group("tail") or ""
        if "undefined2" in tail or "short" in tail:
            total += 2
        if "[2]" in tail or "undefined1" in tail or "char" in tail or "byte" in tail:
            total += 1
        if total <= 0:
            return m.group(0)
        copy_sizes.add(total)
        maybe_dead.update((src, dst, m.group("cnt")))
        return "%s*(_copy_%d *)(%s) = *(_copy_%d *)(%s);" % (
            m.group("indent"), total, " ".join(dst_expr.split()), total, " ".join(src_expr.split())
        )

    rewritten = REP_MOVS_LOOP.sub(replace, body)
    if not copy_sizes:
        return body, copy_sizes
    # Remove local declarations that became completely unused after collapsing the copy loops.
    open_brace = rewritten.find("{")
    if open_brace >= 0:
        head, rest = rewritten[:open_brace + 1], rewritten[open_brace + 1:]
        for var in maybe_dead:
            decl_re = re.compile(r"(?m)^[ \t]+(?:(?:unsigned|signed)\s+)?[A-Za-z_]\w*\s+\**\s*%s\s*;\s*\n" % re.escape(var))
            without_decl = decl_re.sub("", rest, count=1)
            if without_decl != rest and not re.search(r"\b%s\b" % re.escape(var), without_decl):
                rest = without_decl
        rewritten = head + rest
    return rewritten, copy_sizes


def convert_while_to_for(body):
    """Convert Ghidra `v = init; while (cond) { ...; v = v + step; }` into `for (v = init; cond; v = v + step)`."""
    lines = body.splitlines(keepends=True)
    out = []
    i = 0
    n = len(lines)
    init_re = re.compile(r"^(?P<indent>[ \t]+)(?P<var>\w+)\s*=\s*(?P<init>[^;]+);\s*$")
    while_re = re.compile(r"^(?P<indent>[ \t]+)while\s*\((?P<cond>.+)\)\s*\{\s*$")
    while i < n:
        m_init = init_re.match(lines[i].rstrip("\r\n"))
        if m_init and i + 1 < n:
            m_while = while_re.match(lines[i + 1].rstrip("\r\n"))
            if m_while and m_while.group("indent") == m_init.group("indent"):
                var = m_init.group("var")
                cond = m_while.group("cond").strip()
                if re.search(r"\b%s\b" % re.escape(var), cond):
                    # Find matching closing brace of this while loop.
                    depth = 1
                    j = i + 2
                    while j < n and depth > 0:
                        depth += lines[j].count("{") - lines[j].count("}")
                        j += 1
                    close_idx = j - 1
                    if depth == 0 and close_idx > i + 2:
                        step_line = lines[close_idx - 1].strip()
                        step_re = re.fullmatch(
                            r"%s\s*=\s*%s\s*([+-])\s*([^;]+);" % (re.escape(var), re.escape(var)),
                            step_line,
                        )
                        if step_re and "continue;" not in "".join(lines[i + 2:close_idx - 1]):
                            step_expr = "%s = %s %s %s" % (var, var, step_re.group(1), step_re.group(2).strip())
                            indent = m_init.group("indent")
                            out.append("%sfor (%s = %s; %s; %s) {\n" % (
                                indent, var, m_init.group("init").strip(), cond, step_expr
                            ))
                            inner = convert_while_to_for("".join(lines[i + 2:close_idx - 1]))
                            out.append(inner)
                            out.append(lines[close_idx])
                            i = close_idx + 1
                            continue
        out.append(lines[i])
        i += 1
    return "".join(out)


def needed_prelude(body):
    """Includes and typedefs for the type names the body uses that the standard prelude lacks."""
    lines = [line for name, line in EXTRA_TYPES.items() if re.search(r"\b%s\b" % name, body)]
    return "".join(line + "\n" for line in sorted(set(lines), key=lambda line: (not line.startswith("#"), line)))


def access_sizes(session, va):
    """Map data address -> set of (size, float) for every memory operand in the oracle function."""
    code = match.oracle_extent(session.oracle, session.inventory, va)
    sizes = {}
    for _, _, text in match.disassemble(code, va):
        found = re.search(r"\b(byte|word|dword|qword|tbyte) ptr \[([^\]]*)\]", text)
        if not found:
            continue
        for number in re.findall(r"0x([0-9a-f]{6,8})", found[2]):
            address = int(number, 16)
            if address >= 0x00540000:
                floating = text.startswith("f")
                sizes.setdefault(address, set()).add((found[1], floating))
    return sizes


def global_type(name, sizes, signed, body="", ledger=None):
    address = int(name[-8:], 16)
    if name.startswith(("s_", "u_")):
        return "%s %s[]" % ("char" if name.startswith("s_") else "unsigned short", name)
    if name.startswith("PTR_"):
        return "unsigned char *%s" % name
    if re.search(r"\(\*%s\)\s*\(" % re.escape(name), body):
        return "int (*%s)()" % name
    if re.search(r"(?:^|[=(,;{\s])\*%s\b" % re.escape(name), body, re.M) and not re.search(r"\w\s*\*\s*%s\b" % re.escape(name), body):
        return "int *%s" % name
    found = sizes.get(address, set())
    # Ghidra's untyped `DAT_` symbols are single bytes: wider accesses appear as
    # `*(undefined4 *)(&DAT_x + offset)`, so byte arithmetic must keep a byte type.
    escaped = re.escape(name)
    byte_arithmetic = re.search(r"&%s\s*[+-]|\*\)\s*&%s\b|\(\s*\w+\s*\)\s*&%s\b" % (escaped, escaped, escaped), body)
    if ledger and not byte_arithmetic and address in ledger:
        decl, _, status, _ = ledger[address]
        if status in ("consistent", "proven") and not decl.endswith("[]") and "*" not in decl:
            return "%s %s" % (decl, name)
    if name.startswith("DAT_") and byte_arithmetic:
        found = set()
    kinds = {kind for kind, _ in found}
    floating = any(flag for _, flag in found)
    if "qword" in kinds and floating:
        base = "double"
    elif "dword" in kinds and floating and len(kinds) == 1:
        base = "float"
    elif "dword" in kinds:
        base = "int" if signed else "unsigned int"
    elif "word" in kinds:
        base = "short" if signed else "unsigned short"
    elif name.startswith("_DAT_"):
        base = "int" if signed else "unsigned int"
    else:
        base = "char" if signed else "unsigned char"
    return "%s %s" % (base, name)


VARIANTS = (
    {"signed": False, "strip_return": True, "use_ledger": True, "clean_loops": True},
    {"signed": True, "strip_return": True, "use_ledger": True, "clean_loops": True},
    {"signed": False, "strip_return": True, "use_ledger": False, "clean_loops": False},
    {"signed": False, "strip_return": False, "use_ledger": True, "clean_loops": True},
)


def strip_final_return(body):
    """Drop Ghidra's explicit `return;` before the closing brace: written out, VC2 emits a dead jump."""
    return re.sub(r"\n\s*return;\s*\n\}\s*$", "\n}\n", body)


def convert(session, signatures, va, signed=False, strip_return=True, use_ledger=False, clean_loops=False, ledger=None):
    """Compilable C for one function from its pseudocode, or raise ValueError."""
    text = read_pseudocode(va)
    if text is None:
        raise ValueError("no pseudocode")
    body = strip_final_return(text) if strip_return else text
    body = re.sub(r"[ \t]*/\* WARNING:.*?\*/[ \t]*\n?", "", body, flags=re.S)
    body = re.sub(r"\bswitchD_([0-9a-f]+)::(\w+)", r"switchD_\1_\2", body)
    body = body.replace("__thiscall", "__fastcall")
    body = re.sub(r"\btag([A-Z]\w*)\b", r"\1", body)
    # Ghidra's stack0xNN is the caller's stack at entry offset NN: parameter N/4.
    body = re.sub(r"\bstack0x([0-9a-f]+)\b", lambda m: "(*(int *)((char *)&param_1 + %d))" % (int(m[1], 16) - 4), body)
    head = signature(body)
    body = normalise_body(body)
    copy_sizes = set()
    if clean_loops:
        body, copy_sizes = collapse_rep_movs(body)
        body = convert_while_to_for(body)
    if "FUN_%08x" % va not in head:
        raise ValueError("pseudocode head does not name the function")
    sizes = access_sizes(session, va)
    modes = call_modes(session, va)
    runtime = runtime_names(session)
    names = sorted(set(GLOBAL.findall(body)))
    declared_here = set(re.findall(r"\b(\w+)\s*\(", head))
    calls = (set(CALL.findall(body)) | set(re.findall(r"\bFUN_[0-9a-f]{8}\b", body))) - KEYWORDS - declared_here
    hidden, declarations = [], []
    for name in sorted(calls):
        callee = match.symbol_va(name)
        if name.startswith("FUN_") and callee is not None:
            if callee in session.inventory:
                declarations.append(prototype_for_call_arity(signatures.prototype(callee), call_arity(body, name)))
            continue
        if name == "_ftol":
            declarations.append("int _ftol();")
            continue
        if name not in session.oracle.imports:
            continue
        if name in runtime:
            # windows.h pulls in some C runtime prototypes; hide them so the
            # unprototyped cdecl declaration (default argument promotion) wins.
            hidden.append(name)
            declarations.append("%s %s();" % ("double" if name in FLOAT_RUNTIME else "int", name))
            continue
        # A Windows API: windows.h declares it dllimport, which calls through the
        # import slot. When the oracle calls the .text thunk instead, hide the
        # header's declaration and declare a plain stdcall function.
        arguments = ", ".join(["int"] * call_arity(body, name)) or "void"
        if modes.get(name) == "pointer" and not name.startswith("WinG"):
            continue
        if modes.get(name) == "cdecl":
            hidden.append(name)
            declarations.append("int %s();" % name)
            continue
        hidden.append(name)
        prefix = "__declspec(dllimport) " if modes.get(name) == "pointer" else ""
        declarations.append("%sint __stdcall %s(%s);" % (prefix, name, arguments))
    includes = "#include <windows.h>\n" + needed_prelude(body + "\n" + "\n".join(declarations))
    prelude = PRELUDE.replace("#include <windows.h>\n", includes)
    if hidden:
        prelude = prelude.replace(includes, "".join("#define %s %s_hidden\n" % (n, n) for n in hidden)
                                  + includes + "".join("#undef %s\n" % n for n in hidden))
    lines = ["// MATCH: todo", "// Oracle function at virtual address 0x%08x. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely." % va, "", prelude]
    if copy_sizes:
        lines += ["#pragma pack(push, 1)"]
        lines += ["typedef struct { unsigned char b[%d]; } _copy_%d;" % (sz, sz) for sz in sorted(copy_sizes)]
        lines += ["#pragma pack(pop)"]
    active_ledger = ledger if use_ledger else None
    lines += ["extern %s;" % global_type(name, sizes, signed, body, ledger=active_ledger) for name in names]
    lines += declarations
    registers = sorted(name for name in set(GHIDRA_REGISTERS.findall(body))
                       if not re.search(r"(?m)^\s*[A-Za-z_][\w \t*]*\b%s\s*(\[[^\]]*\])?;" % re.escape(name), body))
    if registers:
        body = body.replace("{", "{\n  int %s;" % ", ".join(registers), 1)
    lines += ["", body]
    return "\n".join(lines)


def evaluate(session, candidates):
    """candidates: {path: va}. Returns {path: (score, exact, error, masked score fields or None)}."""
    if not candidates:
        return {}
    prev = getattr(session, "fast_eval", False)
    session.fast_eval = True
    try:
        kind, _, report = session.evaluate_sources(sorted(candidates))
    finally:
        session.fast_eval = prev
    if kind != "original":
        raise SystemExit("match_ghidra needs the original compiler; see docs/MATCHING.md")
    results = {}
    for path, va in candidates.items():
        entry = report[path]
        function = next((item for item in entry["functions"] if item["va"] == va), None)
        if entry["error"] or function is None:
            results[path] = (0.0, False, (entry["error"] or "no function produced").splitlines()[0], None)
        else:
            masked = {"masked": round(function["masked_score"], 4), "masked_differences": function["masked_differences"]}
            results[path] = (function["score"], function["exact"], "; ".join(function["problems"][:2]) or None, masked)
    return results


def keeps_existing_starter(existing, score, masked):
    """True when the starter already on disk is better than a new conversion.

    match_tune.py and match_permute.py improve starters in place, so a rerun of
    the converter must not throw those improvements away.
    """
    if not existing or existing.get("error") and not existing.get("score"):
        return False
    if "unresolved symbol" in str(existing.get("error") or ""):
        return False
    if masked and "masked_differences" in existing:
        return (existing["masked_differences"], -existing["score"]) < (masked["masked_differences"], -score)
    return existing.get("score", 0.0) > score


def _variant_rank(score, exact, masked):
    """Larger is better: exact first, then fewest masked differences, then highest byte score."""
    diffs = masked["masked_differences"] if masked and "masked_differences" in masked else (1 << 30)
    return (1 if exact else 0, -diffs, score)


def run(session, targets, write_exact=True, verbose=False):
    from tools import match_types
    signatures = SignatureTable(session)
    ledger = match_types.by_address()
    work = STARTERS / "work"
    work.mkdir(parents=True, exist_ok=True)
    candidates, sources = {}, {}
    for va in targets:
        seen_texts = set()
        for number, variant in enumerate(VARIANTS):
            try:
                source = convert(session, signatures, va, ledger=ledger, **variant)
            except ValueError as reason:
                if verbose:
                    print("0x%08x skipped: %s" % (va, reason))
                break
            if source in seen_texts:
                continue
            seen_texts.add(source)
            path = work / ("ghidra_v%d_%08x.c" % (number, va))
            path.write_text(source, encoding="utf-8")
            candidates[path.resolve()] = va
            sources[path.resolve()] = source
    results = evaluate(session, candidates)
    best = {}
    for path, (score, exact, error, masked) in results.items():
        va = candidates[path]
        if va not in best or _variant_rank(score, exact, masked) > _variant_rank(best[va][0], best[va][1], best[va][4]):
            best[va] = (score, exact, error, path, masked)
    index = json.loads(INDEX.read_text(encoding="utf-8")) if INDEX.is_file() else {}
    kept = 0
    for va, (score, exact, error, path, masked) in sorted(best.items()):
        key = "%08x" % va
        starter = STARTERS / ("fn_%08x.c" % va)
        if error and score == 0.0 and starter.is_file() and keeps_existing_starter(index.get(key), 0.0, None):
            pass
        elif error and score == 0.0:
            index[key] = {"score": 0.0, "exact": False, "error": error}
            starter.unlink(missing_ok=True)
        elif not exact and starter.is_file() and keeps_existing_starter(index.get(key), score, masked):
            pass
        else:
            starter.write_text(sources[path], encoding="utf-8")
            index[key] = dict({"score": round(score, 4), "exact": exact, "error": error}, **(masked or {}))
        if exact and write_exact:
            destination = match.SRC / ("fn_%08x.c" % va)
            if not destination.exists():
                destination.write_text(sources[path], encoding="utf-8")
                match.stamp(destination, "exact")
                kept += 1
        if verbose:
            print("0x%08x  %s%s" % (va, "EXACT" if exact else "%5.1f%%" % (score * 100), ("  " + error) if error else ""))
    for path in candidates:
        path.unlink(missing_ok=True)
    STARTERS.mkdir(parents=True, exist_ok=True)
    INDEX.write_text(json.dumps(index, indent=1, sort_keys=True), encoding="utf-8")
    return best, kept


def summary(best):
    compiled = [entry for entry in best.values() if not (entry[2] and entry[0] == 0.0)]
    bands = [(1.0, "exact"), (0.95, ">=95%"), (0.9, "90-95%"), (0.8, "80-90%"), (0.6, "60-80%"), (0.0, "<60%")]
    counts = {name: 0 for _, name in bands}
    for score, exact, *_ in compiled:
        for floor, name in bands:
            if (exact and name == "exact") or (not exact and name != "exact" and score >= floor):
                counts[name] += 1
                break
    print("candidates: %d functions, %d compile" % (len(best), len(compiled)))
    print("  " + ", ".join("%s: %d" % (name, counts[name]) for _, name in bands))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("va", nargs="*")
    parser.add_argument("--measure", action="store_true", help="score the converter against functions that are already exact")
    parser.add_argument("--limit", type=int, default=0, help="only the first N targets")
    arguments = parser.parse_args(argv)
    session = match.Session()
    if arguments.va:
        targets = [match.parse_va(text) for text in arguments.va]
    elif arguments.measure:
        report = json.loads((match.OUT / "report.json").read_text(encoding="utf-8"))
        targets = sorted(item["va"] for item in report["functions"] if item["exact"])
    else:
        done = match.defined_function_vas(match.source_files())
        targets = [va for va in session.game_functions() if va not in done]
    if arguments.limit:
        targets = targets[:arguments.limit]
    best, kept = run(session, targets, write_exact=not arguments.measure, verbose=bool(arguments.va))
    summary(best)
    if not arguments.measure:
        print("wrote %d exact sources to src/match; starters in %s" % (kept, STARTERS.relative_to(ROOT).as_posix()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
