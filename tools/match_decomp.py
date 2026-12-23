"""Decompile unoptimised Visual C++ 2.0 code straight from the oracle's instructions.

The oracle was compiled with /Od, so every C statement is one linear run of
instructions, every variable lives in one stack slot and control flow keeps
source order. This tool inverts those templates directly. It keeps what a
byte match needs (one variable per slot, statement order, branch order, loop
form), and pins the frame with a packed struct so the layout is right by
construction. Every result is compiled and compared by ``tools/match.py``; only
EXACT results are written to ``src/match/``. Addresses are virtual addresses.

    python tools/match_decomp.py                 # try every function without exact C
    python tools/match_decomp.py 0x526520 --show # print the C for one function
    python tools/match_decomp.py --measure       # accuracy over functions that already have exact C
    python tools/match_decomp.py --partials      # also save results that beat the existing partial file
"""
import argparse
import bisect
import collections
import concurrent.futures
import itertools
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match, match_debug, match_masm, match_spell

WORK = match.OUT / "decomp"
FTOL = 0x00539C3C
CHKSTK = 0x00539C98
FULL = {}
for _full, _names in {"eax": "eax ax al ah", "ecx": "ecx cx cl ch", "edx": "edx dx dl dh", "ebx": "ebx bx bl bh",
                      "esi": "esi si", "edi": "edi di", "ebp": "ebp bp", "esp": "esp sp"}.items():
    for _name in _names.split():
        FULL[_name] = _full
SIGNED_JUMPS = {"je": "==", "jne": "!=", "jl": "<", "jge": ">=", "jle": "<=", "jg": ">", "js": "<", "jns": ">="}
UNSIGNED_JUMPS = {"jb": "<", "jae": ">=", "jbe": "<=", "ja": ">"}
SETS = {"sete": "==", "setne": "!=", "setl": "<", "setge": ">=", "setle": "<=", "setg": ">"}
UNSIGNED_SETS = {"setb": "<", "setae": ">=", "setbe": "<=", "seta": ">"}
NEGATED = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", "<=": ">", ">": "<="}
PRECEDENCE = {"*": 11, "/": 11, "%": 11, "+": 10, "-": 10, "<<": 9, ">>": 9, "<": 8, ">": 8, "<=": 8, ">=": 8,
              "==": 7, "!=": 7, "&": 6, "^": 5, "|": 4, "&&": 3, "||": 2, "?": 1, "=": 0}


class Unsupported(Exception):
    pass


class Node:
    """Expression or statement. Identity matters: two registers holding one Node hold one evaluated value."""
    __slots__ = ("op", "a", "v", "size", "signed", "factored", "fast")

    def __init__(self, op, *a, v=None, size=4, signed=True):
        self.op, self.a, self.v, self.size, self.signed, self.factored, self.fast = op, list(a), v, size, signed, None, False


def const(value):
    value &= 0xFFFFFFFF
    return Node("const", v=value - (1 << 32) if value & 0x80000000 else value)


def is_const(node, value=None):
    return node.op == "const" and (value is None or node.v == value)


def same(a, b):
    """Equal expressions built from the same evaluated leaves."""
    if a is b:
        return True
    if a.op != b.op or a.v != b.v or a.size != b.size or len(a.a) != len(b.a) or a.op in ("load", "call", "assign"):
        return False
    return all(same(x, y) for x, y in zip(a.a, b.a))


def alike(a, b):
    """Structurally equal expressions, whether or not they were evaluated once."""
    if a is b:
        return True
    return a.op == b.op and a.v == b.v and a.size == b.size and len(a.a) == len(b.a) and all(alike(x, y) for x, y in zip(a.a, b.a))


def scaled(node):
    if node.op == "mul":
        return node.a[0], node.v
    if node.op == "shl" and is_const(node.a[1]):
        return node.a[0], 1 << node.a[1].v
    if node.op == "bin" and node.v == "+" and is_const(node.a[1]):
        # k*x + c with c divisible by k: (x + c/k) * k
        inner, factor = scaled(node.a[0])
        if factor != 1 and node.a[1].v % factor == 0:
            if node.factored is None:
                node.factored = binary("+", inner, const(node.a[1].v // factor))
            return node.factored, factor
    return node, 1


def multiply(node, factor):
    if is_const(node):
        return const(node.v * factor)
    base, old = scaled(node)
    return base if old * factor == 1 else Node("mul", base, v=old * factor)


def binary(op, a, b):
    if op == "+":
        if is_const(b, 0):
            return a
        if is_const(a, 0):
            return b
        (x, m), (y, n) = scaled(a), scaled(b)
        if x is y and not is_const(x):
            return multiply(x, m + n)
        if is_const(b) and a.op == "bin" and a.v == "+" and is_const(a.a[1]):
            return binary("+", a.a[0], const(a.a[1].v + b.v))
        if a.op == "bin" and a.v == "-" and n > 1 and a.a[1] is y:
            return binary("+", a.a[0], multiply(y, n - 1))  # p - x + 175 * x, from p + 174 * x
        if b.op == "bin" and b.v == "-" and m > 1 and b.a[1] is x:
            return binary("+", multiply(x, m - 1), b.a[0])
        if b.op == "and" and b.a[0].op == "sign" and b.a[0].a[0] is a:
            return Node("bias", a, v=b.a[1].v + 1)
    elif op == "-":
        if is_const(b, 0):
            return a
        (x, m), (y, n) = scaled(a), scaled(b)
        if x is y and not is_const(x) and m != n:
            return multiply(x, m - n)
        if b.op == "sign":
            if b.a[0] is a:
                return Node("bias", a, v=2)
            if a.op == "xorsign" and a.a[0] is b.a[0]:
                return Node("abs", a.a[0])
            if a.op == "xorsign" and a.a[0].op == "and" and a.a[0].a[0].op == "abs" and a.a[0].a[0].a[0] is b.a[0]:
                return Node("bin", b.a[0], const(a.a[0].a[1].v + 1), v="%")
            if a.op == "xorsign" and a.a[1] is b:
                return Node("signedback", a.a[0], b.a[0])
    elif op == "^" and b.op == "sign":
        return Node("xorsign", a, b)
    elif op == "&":
        return Node("and", a, b)
    return Node("bin", a, b, v=op)


def shift_right(node, count, signed):
    if is_const(count, 0) and node.op == "and" and is_const(node.a[1]) and node.a[1].v < 0:
        bits = (-node.a[1].v).bit_length() - 1
        if 1 << bits == -node.a[1].v:
            return Node("shl", Node("bin", node.a[0], const(bits), v=">>"), const(bits))
    if signed and node.op == "bias" and is_const(count) and 1 << count.v == node.v:
        return Node("bin", node.a[0], const(node.v), v="/")
    return Node("bin", node if signed else Node("unsigned", node), count, v=">>")


def postponed(statements, cond, temps):
    """`while (n--)`: the compiler tests a copy taken before the step. Returns the remaining statements."""
    if len(statements) < 2:
        return statements
    copy, step = statements[-2:]
    first = cond
    while first.op == "logic":
        first = first.a[0]
    if first.op != "cmp" or step.op != "step" or copy.op != "assign" or copy.v != "=" or copy.a[0].op != "laddr":
        return statements
    value, tested = copy.a[1], first.a[0]
    while value.op in ("raw", "trunc"):
        value = value.a[0]
    if value.op != "load" or not alike(value.a[0], step.a[0]):
        return statements
    signed = True
    while tested.op in ("zext", "sext", "and", "raw", "trunc"):
        signed = signed and tested.op not in ("zext", "and")
        tested = tested.a[0]
    if tested.op != "load" or not alike(tested.a[0], copy.a[0]):
        return statements
    first.a[0] = step
    step.signed = signed
    temps[copy.a[0].v] = 4
    return statements[:-2]


def advanced(statements, cond):
    """`(c = *p++) != 0`: folds the step into the value that was read through the pointer."""
    if len(statements) < 2:
        return statements
    copy, step = statements[-2:]
    first = cond
    while first.op == "logic":
        first = first.a[0]
    if copy.op != "assign":
        return statements
    source = copy.a[1]
    while source.op in ("raw", "trunc"):
        source = source.a[0]
    if first.op != "cmp" or step.op != "step" or copy.v != "=" or first.a[0].op != "load" \
            or not alike(first.a[0].a[0], copy.a[0]) or source.op != "load" or source.a[0].op != "load" \
            or not alike(source.a[0].a[0], step.a[0]):
        return statements
    copy.a[1] = Node("load", step, size=source.size, signed=source.signed)
    first.a[0] = copy
    return statements[:-2]


def comma(statements, cond):
    """A condition that runs statements first: `--n > 0` or `(x = f()) != 0` when it tests what was just stored."""
    first = cond
    while first.op == "logic":
        first = first.a[0]
    last = statements[-1]
    if first.op == "cmp" and last.op in ("assign", "step") and first.a[0].op == "load" and first.a[0].size == last.size \
            and alike(first.a[0].a[0], last.a[0]):
        first.a[0] = Node("prestep", last.a[0], v=last.v, size=last.size) if last.op == "step" else last
        statements = statements[:-1]
    return Node("comma", cond, v=list(statements)) if statements else cond


def negate(cond):
    if cond.op == "cmp":
        return Node("cmp", *cond.a, v=NEGATED[cond.v], signed=cond.signed)
    if cond.op == "logic":
        return Node("logic", negate(cond.a[0]), negate(cond.a[1]), v="||" if cond.v == "&&" else "&&")
    if cond.op == "comma":
        return Node("comma", negate(cond.a[0]), v=cond.v)
    if cond.op == "lnot":
        return cond.a[0]
    return Node("lnot", cond)


class Ins:
    __slots__ = ("address", "size", "m", "ops", "raw", "inner", "text", "target")

    def __init__(self, cs, relocations):
        self.address, self.size, self.raw = cs.address, cs.size, bytes(cs.bytes)
        self.m, self.text = cs.mnemonic, ("%s %s" % (cs.mnemonic, cs.op_str)).strip()
        self.inner = {site - cs.address: relocations[site] for site in range(cs.address, cs.address + cs.size) if site in relocations}
        self.target = None
        self.ops = []
        for operand in cs.operands:
            if operand.type == 1:
                self.ops.append(("reg", cs.reg_name(operand.reg), operand.size))
            elif operand.type == 2:
                self.ops.append(("imm", operand.imm & 0xFFFFFFFF, bool(cs.imm_offset and cs.imm_offset in self.inner)))
            elif operand.type == 3:
                mem = operand.mem
                self.ops.append(("mem", cs.reg_name(mem.base) if mem.base else None, cs.reg_name(mem.index) if mem.index else None,
                                 mem.scale, mem.disp & 0xFFFFFFFF, bool(cs.disp_offset and cs.disp_offset in self.inner), operand.size))
        if self.m == "call" or self.m.startswith("j"):
            if self.ops and self.ops[0][0] == "imm":
                self.target = self.ops[0][1]


class Decompiler:
    def __init__(self, session, va, stdcall, ternaries=True, nested_ifs=True, chosen_values=False):
        self.chosen_values = chosen_values
        self.session, self.va, self.stdcall, self.ternaries, self.nested_ifs = session, va, stdcall, ternaries, nested_ifs
        layout = match_masm.discover(session, va)
        import capstone
        engine = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        engine.detail = True
        self.code, self.relocations = layout.code, layout.relocations
        self.ins = []
        for address in sorted(layout.instructions):
            raw = layout.instructions[address][0]
            self.ins.append(Ins(next(engine.disasm(raw, address, 1)), layout.relocations))
        self.index = {ins.address: i for i, ins in enumerate(self.ins)}
        self.regs, self.pushes, self.fp, self.flags = {}, [], [], None
        self.temps, self.targets, self.gotos = {}, set(), set()
        self.unread = {}
        self.case_at = collections.defaultdict(list)
        self.loops = {}
        self.returns_value = False
        self.breaks, self.continues = [], []
        self.functions, self.imports = {}, {}
        self.structs, self.fills = set(), False
        self.joined, self.labelled = None, set()
        self.return_size, self.commas, self.returns_struct = 4, False, False

    # -- registers and memory ------------------------------------------------

    def use(self, node):
        """Turn a reference to an emitted statement back into its value."""
        if node is None:
            raise Unsupported("read of a register with no known value")
        if node.op == "ref":
            statement, out = node.v
            for position in range(len(out) - 1, -1, -1):
                if out[position] is statement:
                    del out[position]
                    break
            for register, value in list(self.regs.items()):
                if value is node:
                    self.regs[register] = statement
            return statement
        return node

    def read_reg(self, name):
        self.unread.pop(FULL[name], None)
        node = self.use(self.regs.get(FULL[name]))
        if name in ("ah", "bh", "ch", "dh"):
            if node.op == "and" and is_const(node.a[1], 0xFFFF):
                return Node("hibyte", node.a[0], v=True)
            return Node("hibyte", node, v=False)
        if len(name) == 2 and node.op != "const":
            size = 1 if name.endswith("l") else 2
            if node.size == size and node.op == "load":
                return node
            return Node("trunc", node, size=size)
        return node

    def write_reg(self, name, node):
        full = FULL[name]
        if name != full:
            old = self.regs.get(full)
            if old is not None and is_const(old, 0) and node.op == "setcc":
                node = node.a[0]
            elif old is not None and is_const(old, 0):
                size = 1 if name.endswith("l") else 2
                node = Node("load", *node.a, size=size, signed=False) if node.op == "load" else Node("zext", node, size=size)
            elif node.op == "load":
                node = Node("raw", node, size=node.size)
            elif node.op == "const":
                node = Node("raw", node, size=1 if name.endswith("l") else 2)
        self.regs[full] = node
        self.unread[full] = len(self.ins)

    def address(self, op):
        _, base, index, scale, disp, relocated, _ = op
        if base == "esp" or index == "esp":
            raise Unsupported("stack-relative operand")
        terms = None
        signed = disp - (1 << 32) if disp & 0x80000000 else disp
        if base == "ebp" and not relocated:
            terms = Node("laddr", v=signed)
            signed = 0
        elif base:
            terms = self.read_reg(base)
        if index:
            part = multiply(self.read_reg(index), scale)
            terms = part if terms is None else binary("+", terms, part)
        if relocated:
            spot = Node("addr", v=disp)
            return spot if terms is None else Node("bin", spot, terms, v="+")
        if terms is None:
            return const(disp)
        return binary("+", terms, const(signed)) if signed else terms

    def value(self, op, signed=True):
        if op[0] == "reg":
            return self.read_reg(op[1])
        if op[0] == "imm":
            return Node("addr", v=op[1]) if op[2] else const(op[1])
        return Node("load", self.address(op), size=op[6], signed=signed)

    # -- statements ----------------------------------------------------------

    def store(self, out, size, address, value, op="="):
        if value.op == "high":
            last = out[-1] if out else None
            if last is None or last.op != "assign" or last.a[1] is not value.v or value.v.v[1] is not None:
                raise Unsupported("high half of a returned value")
            entry = self.functions.get(value.v.v[0]) or self.imports.get(value.v.v[0])
            entry["struct"] = 8
            self.structs.add(8)
            out[-1] = Node("receive", last.a[0], value.v)
            return out[-1]
        if op == "=" and value.op in ("bin", "and", "shl") and value.a[0].op == "load" and same(value.a[0].a[0], address) \
                and address.op not in ("addr", "laddr"):
            symbol = {"and": "&", "shl": "<<"}.get(value.op, value.v)
            statement = Node("assign", address, value.a[1], v=symbol + "=", size=size)
        else:
            statement = Node("assign", address, value, v=op, size=size)
            if self.merge_copy(statement, out):
                return out[-1]
        out.append(statement)
        reference = Node("ref", v=(statement, out))
        for register, held in list(self.regs.items()):
            if held is value or (held is not None and held.op == "raw" and value.op == "trunc" and held is value.a[0]):
                self.regs[register] = reference
        return statement

    @staticmethod
    def split(address):
        if address.op == "bin" and address.v == "+" and is_const(address.a[1]):
            return address.a[0], address.a[1].v
        return address, 0

    def apart(self, low, high):
        """Distance between two addresses with the same base, or None."""
        if low.op == high.op and low.op in ("laddr", "addr"):
            return high.v - low.v
        (base, start), (other, position) = self.split(low), self.split(high)
        return position - start if same(base, other) else None

    def merge_copy(self, statement, out):
        """Join piecewise moves between two pointers that were each evaluated once: a struct assignment."""
        value = statement.a[1]
        while value.op in ("raw", "trunc"):
            value = value.a[0]
        if not out or value.op != "load" or value.size != statement.size:
            return False
        previous = out[-1]
        if previous.op == "assign" and previous.v == "=":
            held = previous.a[1]
            while held.op in ("raw", "trunc"):
                held = held.a[0]
            if held.op != "load" or held.size != previous.size:
                return False
            source, done = held.a[0], previous.size
        elif previous.op == "copy":
            source, done = previous.a[1], previous.v
        else:
            return False
        for old, new in ((previous.a[0], statement.a[0]), (source, value.a[0])):
            (base, start), (other, position) = self.split(old), self.split(new)
            if base is not other or position != start + done:
                return False
        out[-1] = Node("copy", previous.a[0], source, v=done + statement.size)
        return True

    def import_name(self, ins):
        if ins.target is not None:
            return self.session.oracle.thunk_names.get(ins.target)
        kind = ins.ops[0]
        if kind[0] == "mem" and kind[1] is None and kind[2] is None:
            return self.session.oracle.import_names.get(kind[4])
        return None

    def popped(self, target):
        """Number of stack arguments a function removes itself, or None."""
        extent = match.oracle_extent(self.session.oracle, self.session.inventory, target)
        if extent[-3:-2] == b"\xc2" and extent[-1] == 0:
            return extent[-2] // 4
        sizes = {instruction[2] for instruction in match.disassemble(extent, target) if instruction[2].startswith("ret")}
        size = sizes.pop().split() if len(sizes) == 1 else ()
        return int(size[1], 0) // 4 if len(size) == 2 and int(size[1], 0) < 0x40 else None

    def call(self, i, out):
        ins = self.ins[i]
        following = self.ins[i + 1] if i + 1 < len(self.ins) else None
        cleanup = 0
        if following and following.m == "add" and following.ops[0][:2] == ("reg", "esp"):
            cleanup = following.ops[1][1]
        if ins.target == FTOL:
            self.regs["eax"] = Node("cast", self.pop_fp(out), v="int")
            return i + 1
        name = self.import_name(ins)
        pointer = None
        # Unoptimised code never loads a register for nothing: an unread ecx is the first argument of a `__fastcall`.
        fast = []
        if cleanup == 0 and name is None and "ecx" in self.unread and self.regs.get("ecx") is not None \
                and not (ins.target is None and "ecx" in ins.ops[0][1:3]):
            fast = ["ecx"] + (["edx"] if "edx" in self.unread and self.regs.get("edx") is not None and "edx" not in (ins.ops[0][1:3] if ins.target is None else ()) else [])
            fast = [self.use(self.regs[register]) for register in fast]
        if name is None and ins.target is None:
            pointer = self.value(ins.ops[0])
            name = "indirect"
        elif name is None:
            name = "FUN_%08x" % ins.target
        if name == "memset" and ins.target is not None and any(other.m.startswith("rep stosd") for other in self.ins):
            name = "FUN_%08x" % ins.target  # the name itself is taken by the inline version
        count = cleanup // 4
        arity = self.stdcall.get(name)
        if arity is None and name.startswith("FUN_") and cleanup == 0:
            arity = self.popped(ins.target)
        is_stdcall = cleanup == 0 and arity is not None
        if is_stdcall:
            count = arity
        elif cleanup == 0 and pointer is not None:
            count = len(self.pushes)
        if count > len(self.pushes):
            raise Unsupported("call pops more arguments than were pushed at 0x%08x" % ins.address)
        arguments = [node for node in (self.pushes.pop() for _ in range(count)) if node.op != "half"]
        node = Node("call", *fast, *arguments, v=(name, pointer))
        node.fast = bool(fast)
        self.unread = {}
        if pointer is None:
            table = self.imports if not name.startswith("FUN_") else self.functions
            entry = table.setdefault(name, {"stdcall": is_stdcall and not fast, "fast": bool(fast), "dll": ins.target is None, "calls": [], "double": False})
            entry["calls"].append(node)
        for register in ("eax", "ecx", "edx"):
            self.regs[register] = None
        out.append(node)
        self.regs["eax"] = Node("ref", v=(node, out))
        self.regs["edx"] = Node("high", v=node)
        return i + (2 if cleanup else 1)

    def pop_fp(self, out):
        if self.fp:
            return self.use(self.fp.pop())
        if out and out[-1].op == "call":
            node = out.pop()
            entry = self.functions.get(node.v[0]) or self.imports.get(node.v[0])
            if entry is None:
                raise Unsupported("floating result of an indirect call")
            entry["double"] = True
            return node
        raise Unsupported("empty floating-point stack")

    def short_fill(self, i, register):
        """`lea reg, x; mov [reg], 0; mov [reg + 4], 0; ...` clears an object: (size, next index) or None."""
        done, position = 0, i + 1
        while position < len(self.ins) and self.ins[position].m == "mov":
            to, value = self.ins[position].ops
            if to[:4] != ("mem", register, None, 1) or to[4] != done or value[:2] != ("imm", 0) or value[2]:
                break
            done += to[6]
            position += 1
        return (done, position) if done else None

    def execute(self, i, out):
        """Run one straight-line instruction; returns the next index."""
        ins = self.ins[i]
        m, ops = ins.m, ins.ops
        if m.startswith("rep"):
            self.unread.clear()  # string instructions use ecx, esi and edi without naming them
        if m == "mov":
            if ops[0][0] == "reg":
                self.write_reg(ops[0][1], self.value(ops[1]))
            else:
                address = self.address(ops[0])
                self.store(out, ops[0][6], address, self.value(ops[1]))
        elif m in ("movsx", "movzx"):
            source = self.value(ops[1])
            size = ops[1][2] if ops[1][0] == "reg" else ops[1][6]
            if FULL[ops[0][1]] != ops[0][1]:
                self.regs[FULL[ops[0][1]]] = Node("raw", Node("load", *source.a, size=source.size, signed=m == "movsx") if source.op == "load" else source, size=2)
            elif ops[1][0] == "mem":
                source.signed = m == "movsx"
                self.regs[FULL[ops[0][1]]] = source
            else:
                inner = source.a[0] if source.op == "trunc" else source
                self.regs[FULL[ops[0][1]]] = Node("sext" if m == "movsx" else "zext", inner, size=size)
        elif m == "lea":
            node = self.address(ops[1])
            if node.op == "addr":
                node = Node("addr", v=node.v, size=0)  # an address the compiler reached through an offset
            size = self.short_fill(i, ops[0][1])
            if size:
                out.append(Node("fill", node, v=size[0]))
                return size[1]
            self.write_reg(ops[0][1], node)
        elif m == "adc" and ops[0][0] == "reg" and is_const(self.value(ops[1]), -1) and is_const(self.regs.get(FULL[ops[0][1]]), 0) \
                and self.flags and self.flags[0] == "cmp" and is_const(self.flags[2], 1):
            self.regs[FULL[ops[0][1]]] = Node("unmask", Node("cmp", self.flags[1], const(0), v="=="))
        elif m in ("xor", "sub") and ops[0][0] == "reg" and ops[0] == ops[1]:
            self.unread[FULL[ops[0][1]]] = i
            zero = const(0)
            self.regs[FULL[ops[0][1]]] = zero if ops[0][2] == 4 else Node("raw", zero, size=ops[0][2])
        elif m == "sub" and ops[0][:2] == ("reg", "esp") and ops[1][1] == 8 and self.ins[i + 1].text == "fstp qword ptr [esp]":
            # One double argument fills two stack slots.
            self.pushes += [self.pop_fp(out), Node("half")]
            return i + 2
        elif m in ("add", "sub", "and", "or", "xor", "shl", "sar", "shr", "imul"):
            self.arithmetic(ins, out)
        elif m in ("inc", "dec"):
            if ops[0][0] == "reg":
                node = self.offset_mask(self.use(self.regs.get(FULL[ops[0][1]])), 1 if m == "inc" else -1)
                self.write_reg(ops[0][1], node)
                self.flags = ("cmp", node, const(0))
            else:
                address = self.address(ops[0])
                self.flags = None
                held = [r for r, n in self.regs.items() if n is not None and n.op == "load" and n.size == ops[0][6] and alike(n.a[0], address)]
                statement = Node("step", address, v="++" if m == "inc" else "--", size=ops[0][6])
                out.append(statement)
                for register in held:
                    self.regs[register] = Node("ref", v=(statement, out))
                self.flags = ("result", Node("ref", v=(Node("prestep", address, v=statement.v, size=statement.size), out)), statement, out)
        elif m == "neg":
            node = self.read_reg(ops[0][1])
            if node.op == "bin" and node.v == "-" and is_const(node.a[0], 0):
                node = node.a[1]
            elif node.op == "mask":
                node = Node("ternary", node.a[0], const(1), const(0))
            else:
                node = Node("neg", node)
            self.regs[FULL[ops[0][1]]] = node
        elif m == "not":
            self.regs[FULL[ops[0][1]]] = Node("not", self.read_reg(ops[0][1]))
        elif m == "cdq":
            self.regs["edx"] = Node("sign", self.read_reg("eax"))
        elif m in ("idiv", "div"):
            divisor = self.value(ops[0])
            dividend = self.read_reg("eax")
            if m == "div":
                dividend = Node("unsigned", dividend)
            self.regs["eax"] = Node("bin", dividend, divisor, v="/")
            self.regs["edx"] = Node("bin", dividend, divisor, v="%")
        elif m == "cmp":
            left, right = self.value(ops[0]), self.value(ops[1])
            self.flags = ("cmp", left, right)
        elif m == "test":
            if ops[0] == ops[1]:
                self.flags = ("cmp", self.read_reg(ops[0][1]), const(0))
            elif ops[0][:2] == ("reg", "ah"):
                if not self.flags or self.flags[0] != "fcom":
                    self.flags = ("cmp", Node("and", self.use(self.regs.get("eax")), const(ops[1][1] << 8)), const(0))
                    return i + 1
                self.flags = ("ftest", self.flags[1], self.flags[2], ops[1][1])
            else:
                left, right = self.value(ops[0]), self.value(ops[1])
                if left.op == "load" and ops[0][0] == "mem":
                    left = Node("load", left.a[0])
                if left.op == "trunc":
                    left = left.a[0]
                self.flags = ("cmp", Node("and", left, right), const(0))
        elif m in SETS or m in UNSIGNED_SETS:
            condition = Node("cmp", self.flags[1], self.flags[2], v=(SETS.get(m) or UNSIGNED_SETS[m]), signed=m in SETS)
            self.write_reg(ops[0][1], Node("setcc", condition))
        elif m == "sbb" and ops[0] == ops[1]:
            left, right = self.flags[1], self.flags[2]
            if is_const(right, 1):
                if left.op == "bin" and left.v == "+" and is_const(left.a[1]):
                    condition = Node("cmp", left.a[0], const(-left.a[1].v), v="==")
                else:
                    condition = Node("cmp", left, const(0), v="==")
            else:
                condition = Node("cmp", left, right, v="<", signed=False)
            self.regs[FULL[ops[0][1]]] = Node("mask", condition)
        elif m == "push":
            if ops[0][0] == "reg":
                node = self.use(self.regs.get(FULL[ops[0][1]]))
                self.pushes.append(node)
            else:
                self.pushes.append(self.value(ops[0]))
        elif m == "call":
            return self.call(i, out)
        elif m.startswith("rep stosd"):
            count, value = self.use(self.regs.get("ecx")), self.use(self.regs.get("eax"))
            if not is_const(count) or not is_const(value, 0):
                raise Unsupported("variable fill")
            out.append(Node("fill", self.use(self.regs.get("edi")), v=count.v * 4))
        elif m in ("stosw", "stosb") and out and out[-1].op == "fill":
            out[-1].v += 2 if m == "stosw" else 1
        elif m.startswith("rep movsd") or m in ("movsw", "movsb", "movsd"):
            self.string_move(ins, out)
        elif m.startswith("f"):
            return self.float_instruction(i, out)
        else:
            raise Unsupported("instruction `%s` at 0x%08x" % (ins.text, ins.address))
        return i + 1

    @staticmethod
    def offset_mask(node, amount):
        """Add a constant, folding `cmp; sbb` masks into the ternary they come from.

        The compiler adds once to finish a ternary, so a second addition was written in the source.
        """
        if node.op == "mask":
            return Node("ternary", node.a[0], const(amount - 1), const(amount), v="done")
        if node.op == "ternary" and node.v != "done" and is_const(node.a[1]) and is_const(node.a[2]):
            return Node("ternary", node.a[0], const(node.a[1].v + amount), const(node.a[2].v + amount), v="done")
        if node.op == "raw":
            node = node.a[0]
        return binary("+", node, const(amount))

    def arithmetic(self, ins, out):
        m, ops = ins.m, ins.ops
        symbol = {"add": "+", "sub": "-", "and": "&", "or": "|", "xor": "^", "shl": "<<", "sar": ">>", "shr": ">>", "imul": "*"}[m]
        if ops[0][:2] == ("reg", "esp"):
            raise Unsupported("stack pointer arithmetic at 0x%08x" % ins.address)
        if m == "imul" and len(ops) == 3:
            self.regs[FULL[ops[0][1]]] = multiply(self.value(ops[1]), const(ops[2][1]).v)
            return
        right = self.value(ops[1]) if len(ops) > 1 else const(1)
        if right.op == "trunc":
            right = right.a[0]
        if m in ("shl", "sar", "shr"):
            count = right.a[0] if right.op == "raw" else right
            if count.op == "load" and count.size == 1 and count.a[0].op == "laddr":
                right = Node("load", count.a[0])
        if ops[0][0] == "mem":
            address = self.address(ops[0])
            statement = Node("assign", address, right, v=symbol + "=", size=ops[0][6], signed=m != "shr")
            out.append(statement)
            self.flags = ("result", Node("ref", v=(statement, out)), statement, out)
            return
        full = FULL[ops[0][1]]
        left = self.use(self.regs.get(full))
        if left.op == "raw" and m == "and" and is_const(right):
            left = left.a[0]
            left = Node("load", *left.a, size=left.size, signed=False)
            if right.v == -0xFF01 and left.size == 1:
                node = Node("raw", left, size=2)
            else:
                node = left if right.v == (1 << (8 * left.size)) - 1 else Node("and", left, right)
        elif left.op == "mask" and is_const(right) and m == "and":
            node = Node("ternary", left.a[0], right, const(0))
        elif left.op == "unmask" and is_const(right) and m == "and":
            node = Node("ternary", left.a[0], const(0), right, v="done")  # an addition after this one was written in the source
        elif m == "and" and is_const(right) and left.op == "bin" and left.v == "+" and left.a[0].op == "cmp" and is_const(left.a[1], -1):
            node = Node("ternary", left.a[0], const(0), right)
        elif left.op in ("mask", "ternary") and is_const(right) and m in ("add", "sub"):
            node = self.offset_mask(left, right.v if m == "add" else -right.v)
        elif m == "shl":
            node = Node("shl", left, right) if scaled(left)[1] == 1 or not is_const(right) else multiply(left, 1 << right.v)
        elif m in ("sar", "shr"):
            node = shift_right(left, right, m == "sar")
        elif m == "sub" and is_const(right):
            node = binary("+", left, const(-right.v))
        else:
            node = binary(symbol, left, right)
        self.write_reg(ops[0][1], node)
        self.flags = ("cmp", node, const(0))

    def string_move(self, ins, out):
        if ins.m.startswith("rep"):
            count = self.use(self.regs.get("ecx"))
            if not is_const(count):
                raise Unsupported("variable string move")
            out.append(Node("copy", self.use(self.regs.get("edi")), self.use(self.regs.get("esi")), v=count.v * 4))
        else:
            width = {"movsw": 2, "movsb": 1, "movsd": 4}[ins.m]
            if not out or out[-1].op != "copy":
                out.append(Node("copy", self.use(self.regs.get("edi")), self.use(self.regs.get("esi")), v=0))
            out[-1].v += width

    def float_instruction(self, i, out):
        ins = self.ins[i]
        m, ops = ins.m, ins.ops
        memory = ops[0] if ops and ops[0][0] == "mem" else None
        if m == "fild":
            address = self.address(memory)
            if address.op == "laddr" and out and out[-1].op == "assign" and out[-1].v == "=" and alike(out[-1].a[0], address):
                self.temps[address.v] = 4
                self.fp.append(Node("cast", out.pop().a[1], v="double"))
            else:
                self.fp.append(Node("cast", Node("load", address, size=memory[6]), v="double"))
        elif m == "fld" and memory:
            self.fp.append(Node("fload", self.address(memory), size=memory[6]))
        elif m in ("fld1", "fldz"):
            self.fp.append(Node("fconst", v=1.0 if m == "fld1" else 0.0))
        elif m in ("fmul", "fadd", "fsub", "fdiv", "fsubr", "fdivr", "fiadd", "fimul", "fisub", "fidiv") and memory:
            right = Node("fload", self.address(memory), size=memory[6])
            if m.startswith("fi"):
                right = Node("load", right.a[0], size=memory[6])
                m = "f" + m[2:]
            left = self.pop_fp(out)
            symbol = {"fmul": "*", "fadd": "+", "fsub": "-", "fdiv": "/"}[m[:4]]
            self.fp.append(Node("bin", *((right, left) if m.endswith("r") and m != "fsubr"[:4] and len(m) == 5 else (left, right)), v=symbol))
        elif m in ("fmulp", "faddp", "fsubp", "fdivp", "fsubrp", "fdivrp"):
            right, left = self.pop_fp(out), self.pop_fp(out)
            symbol = {"fmul": "*", "fadd": "+", "fsub": "-", "fdiv": "/"}[m[:4]]
            self.fp.append(Node("bin", *((right, left) if "r" in m[4:] else (left, right)), v=symbol))
        elif m == "fchs":
            self.fp.append(Node("neg", self.pop_fp(out)))
        elif m in ("fst", "fstp") and memory:
            address = self.address(memory)
            statement = Node("fassign", address, self.pop_fp(out), size=memory[6])
            if self.flags and self.flags[0] == "fcom" and self.flags[1] is statement.a[1]:
                self.flags = ("fcom", statement, self.flags[2])
                return i + 1
            out.append(statement)
            if m == "fst":
                self.fp.append(Node("fload", address, size=memory[6]))
        elif m in ("fcomp", "fcom") and memory:
            left = self.pop_fp(out)
            self.flags = ("fcom", left, Node("fload", self.address(memory), size=memory[6]))
            if m == "fcom":
                self.fp.append(left)
        elif m == "fcompp":
            left, right = self.pop_fp(out), self.pop_fp(out)
            self.flags = ("fcom", left, right)
        elif m == "fnstsw":
            pass
        else:
            raise Unsupported("instruction `%s` at 0x%08x" % (ins.text, ins.address))
        return i + 1

    def jump_condition(self, ins):
        """Condition under which a conditional jump is taken."""
        flags = self.flags
        if flags is None:
            raise Unsupported("conditional jump without flags at 0x%08x" % ins.address)
        if flags[0] == "ftest":
            symbol = {0x41: "<=", 0x01: "<", 0x40: "=="}.get(flags[3])
            if symbol is None or ins.m not in ("je", "jne"):
                raise Unsupported("floating test 0x%x at 0x%08x" % (flags[3], ins.address))
            condition = Node("cmp", flags[1], flags[2], v=symbol)
            return condition if ins.m == "jne" else negate(condition)
        if flags[0] == "result":
            _, reference, statement, out = flags
            if out and out[-1] is statement:
                out.pop()
            symbol = SIGNED_JUMPS.get(ins.m)
            if symbol is None:
                raise Unsupported("jump `%s` after a memory operation" % ins.text)
            return Node("cmp", reference.v[0], const(0), v=symbol)
        if flags[0] != "cmp":
            raise Unsupported("unknown flags at 0x%08x" % ins.address)
        symbol = SIGNED_JUMPS.get(ins.m) or UNSIGNED_JUMPS.get(ins.m)
        if symbol is None:
            raise Unsupported("jump `%s`" % ins.text)
        return Node("cmp", flags[1], flags[2], v=symbol, signed=ins.m in SIGNED_JUMPS)

    # -- control flow ----------------------------------------------------------

    def snapshot(self):
        return dict(self.regs), list(self.pushes), list(self.fp), self.flags

    def restore(self, state):
        self.regs, self.pushes, self.fp, self.flags = dict(state[0]), list(state[1]), list(state[2]), state[3]

    def at(self, i):
        return self.ins[i].address if i < len(self.ins) else self.va + len(self.code)

    def is_jcc(self, i):
        return self.ins[i].m.startswith("j") and self.ins[i].m != "jmp"

    def arm(self, start, stop):
        """One arm of a materialised ?: as (value, slot), or None."""
        self.regs, out, position = {}, [], start
        while position < stop and not self.ins[position].m.startswith("j"):
            position = self.execute(position, out)
        if position < stop:
            found = self.materialised(position, stop) if not out and self.is_jcc(position) else None
            return found[:2] if found is not None and found[2] == stop else None
        if len(out) != 1 or out[0].op != "assign" or out[0].v != "=" or out[0].size != 4 or out[0].a[0].op != "laddr" or out[0].a[0].v > 0:
            return None
        return out[0].a[1], out[0].a[0].v

    def materialised(self, i, limit):
        """`c ? x : y` stored in a compiler temporary, starting at the jump i: (expression, slot, index of the join) or None."""
        state = self.snapshot()
        try:
            condition, target, after = self.condition_chain(i, limit, plain=True)
            middle = self.index.get(target)
            if middle is None or not after < middle < limit or self.ins[middle - 1].m != "jmp":
                return None
            join = self.index.get(self.ins[middle - 1].target)
            if join is None or not middle < join <= limit:
                return None
            left = self.arm(after, middle - 1)
            right = self.arm(middle, join) if left is not None else None
            if right is None or left[1] != right[1]:
                return None
        except Unsupported:
            return None
        finally:
            self.restore(state)
        pair = [value.v if value.op == "const" else None for value in (left[0], right[0])]
        # The compiler stores a compound condition and folds a single comparison.
        if condition.op == "cmp" and pair in ([1, 0], [0, 1]):
            node = condition if pair == [1, 0] else negate(condition)
        else:
            node = Node("ternary", condition, left[0], right[0])
        return node, left[1], join

    def tested(self, i, limit):
        """A materialised ?: that is only compared with zero: (condition of the jump being taken, index of that jump) or None."""
        if not self.ternaries:
            return None
        found = self.materialised(i, limit)
        if found is None:
            return None
        node, slot, join = found
        if node.op == "cmp":
            return None
        spot = ("mem", "ebp", None, 1, slot & 0xFFFFFFFF, False, 4)
        if self.chosen_values and node.op == "ternary" and join + 1 < limit and self.ins[join].m == "cmp" and self.ins[join].ops[0] == spot \
                and self.ins[join].ops[1][0] == "imm" and self.is_jcc(join + 1) and sum(spot in ins.ops for ins in self.ins) == 3:
            self.temps[slot] = 4  # (c ? a : b) == 1
            self.forget()
            self.flags = ("cmp", node, const(self.ins[join].ops[1][1]))
            return self.jump_condition(self.ins[join + 1]), join + 1
        if join + 1 >= limit or self.ins[join].m != "cmp" or self.ins[join].ops[0] != spot \
                or self.ins[join].ops[1][:2] != ("imm", 0) or self.ins[join + 1].m not in ("je", "jne"):
            return None
        inside = sum(spot in ins.ops for ins in self.ins[i:join])
        if inside + 1 != sum(spot in ins.ops for ins in self.ins):
            return None
        self.temps[slot] = 4
        self.forget()
        node = Node("held", node, v=slot)
        return node if self.ins[join + 1].m == "jne" else negate(node), join + 1

    def condition_chain(self, i, limit, plain=False):
        """Longest run of conditions starting at the jump i that forms one C condition.

        Returns (condition that falls through, index of the jump target, next index).
        """
        found = None if plain else self.tested(i, limit)
        if found is not None:
            taken, i = found
        else:
            taken = self.jump_condition(self.ins[i])
        items = [(taken, self.ins[i].target, i + 1)]
        states = [self.snapshot()]
        position = i + 1
        while position < limit and len(items) < 24:
            start, out = position, []
            if self.at(start) in self.back_jumps:
                break  # a loop starts here
            try:
                while position < limit and not self.ins[position].m.startswith("j"):
                    position = self.execute(position, out)
                    if self.at(position) in self.back_jumps:
                        raise Unsupported("loop head")
                if position >= limit or not self.is_jcc(position) or self.pushes != states[0][1]:
                    break
                found = None if plain or out else self.tested(position, limit)
                if found is not None:
                    taken, position = found
                else:
                    taken = self.jump_condition(self.ins[position])
                if out:
                    if not self.commas or any(node.op not in ("assign", "step", "call") for node in out):
                        break
                    if len(out) > 2:
                        break
                    out = postponed(out, taken, self.temps)
                    taken = comma(out, taken) if out else taken
                    if taken.op == "comma" and self.nested_ifs:
                        break  # the compiler would store the condition before the comma in a temporary
                items.append((taken, self.ins[position].target, position + 1))
            except Unsupported:
                break
            states.append(self.snapshot())
            position += 1
            if self.ins[position - 1].target <= self.at(start):
                break
        for count in range(len(items), 0, -1):
            merged = self.reduce_conditions(items[:count])
            if merged is not None:
                self.restore(states[count - 1])
                return merged
        raise Unsupported("condition")

    def leading_condition(self, start, stop):
        """Condition chain that begins at an instruction rather than a jump: (condition, target, next index) or None.

        Statements in front of the first jump become comma operands, as in `while (--n > 0)`.
        """
        state, trial, position = self.snapshot(), [], start
        try:
            while position < stop and not self.ins[position].m.startswith("j"):
                position = self.execute(position, trial)
            if position < stop and self.is_jcc(position) and all(node.op in ("assign", "step", "call") for node in trial):
                before = self.commas
                self.commas = before or bool(trial)
                try:
                    condition, target, after = self.condition_chain(position, stop)
                finally:
                    self.commas = before
                trial = advanced(postponed(trial, condition, self.temps), condition) if trial else trial
                return (comma(trial, condition) if trial else condition), target, after
        except Unsupported:
            pass
        self.restore(state)
        return None

    def reduce_conditions(self, items):
        # Each entry: (falls through when true, target when false, address after it)
        work = [(negate(taken), target, self.at(after), after) for taken, target, after in items]
        changed = True
        while len(work) > 1 and changed:
            changed = False
            for k in range(len(work) - 1):
                (a, ta, _, _), (b, tb, after, after_index) = work[k], work[k + 1]
                if ta == tb:
                    work[k:k + 2] = [(Node("logic", a, b, v="&&"), tb, after, after_index)]
                elif ta == after:
                    work[k:k + 2] = [(Node("logic", negate(a), b, v="||"), tb, after, after_index)]
                else:
                    continue
                changed = True
                break
        return (work[0][0], work[0][1], work[0][3]) if len(work) == 1 else None

    def forget(self):
        self.regs, self.flags = {}, None

    def last_back_jump(self, i, end):
        """Outermost loop headed at i that ends before end: (index of the closing jump)."""
        limit = min(end, self.loops.get(i, end))
        for j in self.back_jumps.get(self.at(i), []):
            if i <= j < limit:
                return j
        return None

    def block(self, i, end):
        out = []
        while i < end:
            address = self.at(i)
            clean = not self.pushes and not self.fp
            for label in self.case_at.pop(address, []):
                out.append(Node("case", v=label))
                self.forget()
            if address in self.targets:
                if address not in self.labelled:
                    self.labelled.add(address)
                    out.append(Node("label", v=address))
                if clean and self.joined != address:
                    self.forget()
            back = self.last_back_jump(i, end)
            if back is not None:
                finish = self.loop(i, back, out)
                i = i if finish is None else finish
                continue
            ins = self.ins[i]
            if ins.m == "jmp":
                i = self.jump(i, end, out)
            elif self.is_jcc(i):
                i = self.branch(i, end, out)
            else:
                i = self.execute(i, out)
        return out

    def end_label(self, i, body):
        """Label the end of a body whose closing jump, absorbed by the statement around it, is itself a target."""
        address = self.at(i)
        if address in self.targets and address not in self.labelled:
            self.labelled.add(address)
            body.append(Node("label", v=address))
        return body

    def loop(self, i, back, out):
        """while, for(;;) and do-while loops whose first instruction is i."""
        saved = self.loops.get(i)
        self.loops[i] = back
        finish = back + 1
        if self.is_jcc(back):
            body = self.nested(i, back, None, None)
            condition = self.jump_condition(self.ins[back])
            self.forget()
            condition = self.joined_tests(body, condition, self.at(finish), self.at(i))
            out.append(Node("dowhile", condition, v=body))
        else:
            start = i
            condition, body_start = None, i
            state = self.snapshot()
            found = self.leading_condition(i, back)
            if found is not None and self.reaches(self.at(finish), found[1]):
                condition, body_start = found[0], found[2]
            else:
                self.restore(state)
            jumps = {self.is_jcc(k) for k in range(body_start, back) if self.ins[k].target == self.at(finish) and self.ins[k].m.startswith("j")
                     and not (self.ins[k].m == "jmp" and self.ins[k - 1].m == "jmp" and self.at(k) not in self.targets)}
            if jumps == {True}:
                # `break` is a plain jump, so a test that skips the jump back belongs to `if (...) { ...; goto head; }`.
                self.back_jumps[self.at(i)].remove(back)
                if not self.back_jumps[self.at(i)]:
                    del self.back_jumps[self.at(i)]
                self.loops.pop(i, None)
                if saved is not None:
                    self.loops[i] = saved
                self.restore(state)
                return None
            body = self.end_label(back, self.nested(body_start, back, self.at(finish), self.at(start)))
            self.forget()
            out.append(Node("while", condition, v=body))
        if saved is None:
            self.loops.pop(i, None)
        else:
            self.loops[i] = saved
        return finish

    def joined_tests(self, body, condition, leave, head):
        """`do { ... } while (a && b)`: the tests in front of the closing jump leave the loop or start it again."""
        if len(body) > 1 and body[-1].op == "step" and body[-2].op == "if":
            trial = comma([body[-1]], condition)  # } while (a && ++b < 10);
            if trial.op != "comma":
                body.pop()
                condition = trial
        while body and body[-1].op == "if" and body[-1].v[1] is None and [node.op for node in body[-1].v[0]] == ["goto"]:
            target = body[-1].v[0][0].v
            if target not in (leave, head):
                break
            test = body.pop().a[0]
            condition = Node("logic", negate(test), condition, v="&&") if target == leave else Node("logic", test, condition, v="||")
        return condition

    def nested(self, start, end, breaks, continues):
        self.breaks.append(breaks)
        self.continues.append(continues if continues is not None else (self.continues[-1] if self.continues and breaks is not None else None))
        self.regs = {}
        try:
            return self.block(start, end)
        finally:
            self.breaks.pop()
            self.continues.pop()

    def jump(self, i, end, out):
        ins = self.ins[i]
        target = ins.target
        if target is None:
            raise Unsupported("indirect jump at 0x%08x" % ins.address)
        destination = self.index.get(target)
        if destination is None:
            raise Unsupported("jump outside the function at 0x%08x" % ins.address)
        if i < destination < end:
            following = self.switch(i, destination, end, out)
            if following is not None:
                return following
            # for loop: jmp COND; STEP: ...; COND: ...; body; jmp STEP
            back = self.last_back_jump(i + 1, end)
            if back is not None and not self.is_jcc(back) and i + 1 < destination <= back:
                return self.for_loop(i, destination, back, out)
        if target == self.epilogue_address:
            value, high = self.regs.get("eax"), self.regs.get("edx")
            if value is not None and high is not None and value.op == high.op == "load" and self.apart(value.a[0], high.a[0]) == 4:
                self.returns_struct = True
                self.structs.add(8)
                out.append(Node("return", Node("block", value.a[0], v=8)))
                self.forget()
                return i + 1
            node = None
            if self.returns_value and value is not None:
                if value.op == "raw":
                    self.return_size = value.size
                if value.op != "ref" or value.v[0].op == "call" or self.sets_eax(i - 1):
                    node = self.use(value)
            elif self.returns_value and self.fp:
                node = self.fp.pop()
            out.append(Node("return", *([node] if node is not None else [])))
        elif self.breaks and self.reaches(self.breaks[-1], target):
            out.append(Node("break"))
        elif self.continues and target == self.continues[-1]:
            out.append(Node("continue"))
        else:
            self.gotos.add(target)
            out.append(Node("goto", v=target))
        self.forget()
        return i + 1

    def reaches(self, place, target):
        """Whether a jump to place may appear as a jump to target (the compiler follows chains of jumps)."""
        for _ in range(8):
            if place == target:
                return True
            i = self.index.get(place) if place is not None else None
            if i is None or self.ins[i].m != "jmp" or self.ins[i].target is None:
                return False
            place = self.ins[i].target
        return False

    def for_loop(self, i, test, back, out):
        head = i + 1
        out += [Node("case", v=label) for label in self.case_at.pop(self.at(test), [])]
        saved = self.loops.get(head)
        self.loops[head] = back
        finish = back + 1
        self.forget()
        step = self.block(head, test)
        step = [node for node in step if node.op != "label"]
        if any(node.op not in ("assign", "fassign", "step", "call") for node in step):
            raise Unsupported("loop step with control flow at 0x%08x" % self.at(head))
        self.forget()
        condition, body_start = None, test
        found = self.leading_condition(test, back)
        if found is not None and self.reaches(self.at(finish), found[1]):
            condition, body_start = found[0], found[2]
        body = self.end_label(back, self.nested(body_start, back, self.at(finish), self.at(head)))
        self.forget()
        start = None
        if out and step and out[-1].op == "assign" and out[-1].v == "=" and step[-1].op in ("assign", "step") and alike(out[-1].a[0], step[-1].a[0]):
            start = out.pop()
        out.append(Node("for", v=(start, condition, step, body)))
        if saved is None:
            self.loops.pop(head, None)
        else:
            self.loops[head] = saved
        return finish

    def branch(self, i, end, out):
        state = self.snapshot()
        condition, target, after = self.condition_chain(i, end)
        destination = self.index.get(target)
        if destination is not None and after < destination <= end and self.ins[destination - 1].m == "jmp" and any(
                self.is_jcc(j) and self.ins[j].target == target for j in range(after, destination - 1)):
            # The else arm is entered from a later test too: `if (a && (x = f(), x))`.
            self.restore(state)
            before, self.commas = self.commas, True
            try:
                condition, target, after = self.condition_chain(i, end)
            finally:
                self.commas = before
            destination = self.index.get(target)
            shared = destination is not None and any(
                self.is_jcc(j) and self.ins[j].target == target for j in range(after, destination - 1))
        else:
            shared = False
        if destination is None or destination < after or destination > end:
            self.gotos.add(target)
            out.append(Node("if", negate(condition), v=([Node("goto", v=target)], None)))
            self.forget()
            return after
        last = self.ins[destination - 1]
        otherwise = None
        if destination - 1 >= after and last.m == "jmp" and last.target is not None and (
                last.target > target or (last.target == target and destination - 2 >= after and self.ins[destination - 2].m == "jmp")):
            otherwise = self.index.get(last.target)
            if otherwise is not None and otherwise > end:
                otherwise = None
            if last.target == self.epilogue_address and self.returns_value and not (
                    destination - 2 >= after and self.ins[destination - 2].m == "jmp"):
                otherwise = None
            if shared and self.nested_ifs:
                otherwise = None  # a test inside the body goes to the same place, so that place is no else arm
        held = (self.pushes, self.fp)
        clamp = self.clamp(condition, after, destination)
        if clamp is not None:
            self.regs, self.joined = clamp, target
            return destination
        self.pushes, self.fp = [], []
        self.regs = {}
        then = self.block(after, destination - 1 if otherwise is not None else destination)
        left = self.regs.get("eax")
        self.forget()
        if otherwise is not None:
            self.end_label(destination - 1, then)
        other = None
        if otherwise is not None:
            other = self.block(destination, otherwise)
            right = self.regs.get("eax")
            self.forget()
            if left is not None and right is not None and left.op != "ref" and right.op != "ref" and not then and not other:
                self.regs["eax"], self.joined = Node("ternary", condition, left, right), last.target
                self.pushes, self.fp = held
                return otherwise
        if self.pushes or self.fp:
            raise Unsupported("arguments pushed inside a branch at 0x%08x" % self.at(i))
        self.pushes, self.fp = held
        out.append(Node("if", condition, v=(then, other)))
        return otherwise if otherwise is not None else destination

    def clamp(self, condition, start, stop):
        """`x < y ? x : y`: the jump skips only a load of a register that already holds the other arm. Returns the registers."""
        if stop - start > 6:
            return None
        state, trial, position = self.snapshot(), [], start
        try:
            while position < stop and not self.ins[position].m.startswith("j"):
                position = self.execute(position, trial)
        except Unsupported:
            position = -1
        if position == stop and not trial and self.pushes == state[1] and self.ins[stop - 1].ops:
            register = FULL.get(self.ins[stop - 1].ops[0][1])
            old, new = state[0].get(register), self.regs.get(register)
            if old is not None and new is not None and new is not old and old.op not in ("ref", "raw") and new.op != "ref" \
                    and any(value is old or alike(value, old) for value in condition.a if isinstance(value, Node)):
                return dict(state[0], **{register: Node("ternary", negate(condition), old, new)})
        self.restore(state)
        return None

    def sets_eax(self, i):
        ins = self.ins[i]
        return ins.m not in ("call", "push", "cmp", "test") and bool(ins.ops) and ins.ops[0][0] == "reg" and FULL.get(ins.ops[0][1]) == "eax"

    # -- switch ------------------------------------------------------------------

    def switch(self, i, dispatch, end, out):
        if not out or out[-1].op != "assign" or out[-1].v != "=" or out[-1].a[0].op != "laddr" or out[-1].size != 4:
            return None
        slot = out[-1].a[0].v
        spot = ("mem", "ebp", None, 1, slot & 0xFFFFFFFF, False, 4)
        if spot not in self.ins[dispatch].ops:
            if self.ins[dispatch].m != "jmp" or sum(spot in ins.ops for ins in self.ins) != 1:
                return None
        cases, default, last, explicit, alone = {}, None, dispatch, set(), set()
        unsigned = False
        seen, work = set(), [(dispatch, 0, None, None)]
        while work:
            position, bias, low, high = work.pop()
            compared = bound = None
            while position < end and position not in seen:
                ins = self.ins[position]
                if ins.m in ("cmp", "sub", "dec", "inc", "add", "mov") and spot not in ins.ops:
                    if not (ins.m == "mov" and ins.ops[0][0] == "reg" and ins.ops[1][0] == "mem" and ins.inner):
                        break
                seen.add(position)
                last = max(last, position)
                if ins.m == "cmp":
                    compared = const(ins.ops[1][1]).v + bias
                elif ins.m in ("sub", "add"):
                    amount = const(ins.ops[1][1]).v
                    bias += amount if ins.m == "sub" else -amount
                elif ins.m in ("dec", "inc"):
                    bias += 1 if ins.m == "dec" else -1
                elif ins.m == "mov" and spot in ins.ops:
                    pass
                elif ins.m == "mov":
                    bound = (bound[0], ins.ops[1][4]) if bound else None
                elif (ins.m == "xor" and ins.ops[0] == ins.ops[1]) or (ins.m == "and" and ins.ops[1][:2] == ("imm", 0xFF)):
                    pass
                elif ins.m == "jmp" and ins.target is None:
                    if bound is None:
                        return None
                    count, bytes_at = bound
                    table = next(iter(ins.inner.values()))
                    for k in range(count + 1):
                        entry = k if bytes_at is None else self.code[bytes_at - self.va + k]
                        cases[k + bias] = struct.unpack_from("<I", self.code, table - self.va + 4 * entry)[0]
                    break
                elif ins.m.startswith("j"):
                    target = self.index.get(ins.target)
                    if target is None:
                        return None
                    inside = target >= dispatch and target < end and spot in self.ins[target].ops and self.ins[target].m in ("cmp", "sub", "dec")
                    if inside:
                        unsigned = unsigned or ins.m in UNSIGNED_JUMPS
                        if ins.m in ("jg", "ja"):
                            work.append((target, bias, compared + 1, high))
                            high = compared
                        elif ins.m in ("jl", "jb"):
                            work.append((target, bias, low, compared - 1))
                            low = compared
                        else:
                            work.append((target, bias, low, high))
                    elif ins.m == "je":
                        cases[compared] = ins.target
                        explicit.add(compared)
                        alone.add(compared)
                        low = compared + 1 if low == compared else low
                    elif ins.m in ("ja", "jg"):
                        default, high = ins.target, compared
                    elif ins.m in ("jl", "jb"):
                        unsigned = unsigned or ins.m == "jb"
                        low = compared
                    elif ins.m in ("jle", "jbe", "jge", "jae"):
                        unsigned = unsigned or ins.m in ("jbe", "jae")
                        first, final = (low, compared) if ins.m in ("jle", "jbe") else (compared, high)
                        if first is None or final is None or final - first > 512:
                            return None
                        for value in range(first, final + 1):
                            cases[value] = ins.target
                            explicit.add(value)
                        if ins.m in ("jle", "jbe"):
                            low = compared + 1
                        else:
                            high = compared - 1
                    elif ins.m == "jmp":
                        default = ins.target
                    else:
                        return None
                    if ins.m == "ja" and compared is not None:
                        bound = (compared - bias, None)
                    if ins.m == "jmp":
                        break
                else:
                    seen.discard(position)
                    break
                position += 1
        finish = last + 1
        after = self.at(finish)
        # Tables sit between the dispatch and the code that follows it.
        if default is None:
            return None
        # The compiler's copy of the switch value is read by the dispatch code and nothing else.
        if sum(spot in ins.ops for ins in self.ins) != 1 + sum(spot in self.ins[k].ops for k in seen):
            return None
        expression = out.pop().a[1]
        if unsigned:
            expression = Node("unsigned", expression)
        self.temps[slot] = 4
        body_end = dispatch
        exits = {after} | ({self.ins[finish].target} if finish < len(self.ins) and self.ins[finish].m == "jmp" and not self.case_at.get(after) else set())
        if self.ins[dispatch - 1].m == "jmp" and self.ins[dispatch - 1].target in exits and dispatch - 1 > i \
                and self.at(dispatch - 1) not in cases.values() and default != self.at(dispatch - 1):
            body_end = dispatch - 1
        if default in exits and not i < self.index.get(default, 0) < body_end:
            default = after
        # The compiler sends a case whose first statement is a jump straight to where that jump goes.
        idle = {}
        for k in range(i + 1, body_end):
            if self.ins[k].m == "jmp" and (k == i + 1 or self.ins[k - 1].m == "jmp") and self.at(k) not in cases.values() and self.at(k) != default:
                idle.setdefault(self.ins[k].target, []).append(self.at(k))
        table = [target for value, target in cases.items() if value not in explicit]
        for target in sorted(set(table)):
            if table.count(target) > 1 and default not in table and i < self.index.get(target, 0) < body_end \
                    and self.ins[self.index[target]].m == "jmp" and self.ins[self.index[target]].target == default:
                default = target
                break
        else:
            if default != after and not i < self.index.get(default, 0) < body_end and idle.get(default):
                default = idle[default].pop()
        trailing = []
        for value in sorted(cases):
            target = cases[value]
            if target != after and target != default and not i < self.index.get(target, 0) < body_end and idle.get(target):
                target = idle[target].pop(0)
            if target == default and value not in explicit:
                continue
            if target == after:
                trailing.append(value)
            else:
                self.case_at[target].append("case %s:" % number(value))
        if default != after:
            self.case_at[default].append("default:")
        inherited = self.continues[-1] if self.continues else None
        self.breaks.append(after)
        self.continues.append(inherited)
        self.regs = {}
        body = self.block(i + 1, body_end)
        self.breaks.pop()
        self.continues.pop()
        # `case 5: break;` after another break: the case goes straight to the end, but its own jump is still there.
        ends = ("break", "return", "goto", "continue")
        idle = [k for k in range(len(body)) if body[k].op in ("break", "return") and (k == 0 or body[k - 1].op in ends)]
        if idle:
            # Neighbouring values are compared together when they share a label, so separate tests mean separate cases.
            groups = [[] for _ in idle]
            for position, value in enumerate(trailing):
                place = min(position, len(idle) - 1)
                if groups[place] and groups[place][-1] == value - 1 and {value - 1, value} <= alone:
                    place = 0
                groups[place].append(value)
            for k, values in reversed(list(zip(idle, groups))):
                body[k:k] = [Node("case", v="case %s:" % number(value)) for value in values]
            trailing = []
        if trailing:
            body += [Node("case", v="case %s:" % number(value)) for value in trailing]
        for label in self.case_at.pop(self.at(body_end), []) if body_end != dispatch else []:
            body.append(Node("case", v=label))
            body.append(Node("break"))
        sparse = len(cases) > 3 and len(explicit) == len(cases) and max(cases) - min(cases) < 255
        if sparse and default == after and body and body[0].op in ("break", "return") and not body[0].a:
            # Four values this close would use a jump table; tests mean another value further away ends the switch.
            body[:1] = [Node("case", v="case %s:" % number(min(cases) + 256)), Node("break")]
        elif default == after and len(body) > 1 and body[-1].op == "break" and self.at(body_end - 1) not in self.targets and body[-2].op in ("break", "return", "goto", "continue"):
            body[-1:] = [Node("case", v="default:"), Node("break")]
        elif default == after and body and body[0].op in ("break", "return") and not body[0].a:
            body.insert(0, Node("case", v="default:"))
        for k in range(1, len(body)):
            # Of two returns in a row the compiler drops the second; its jump is there because it was a break.
            if after == self.epilogue_address and all(node.op == "return" and not node.a for node in body[k - 1:k + 1]):
                body[k] = Node("break")
        self.forget()
        out.append(Node("switch", expression, v=body))
        if finish + 1 < len(self.ins) and self.ins[finish].m == "jmp" and self.ins[finish].target == self.at(finish + 1) and after not in self.targets:
            return finish + 1  # the switch leaves a jump to the next instruction behind
        return finish

    # -- whole function -------------------------------------------------------------

    def run(self):
        texts = [ins.text for ins in self.ins]
        if texts[:2] != ["push ebp", "mov ebp, esp"]:
            raise Unsupported("nonstandard prologue")
        i, self.frame = 2, 0
        if self.ins[i].m == "sub" and self.ins[i].ops[0][1] == "esp":
            self.frame = self.ins[i].ops[1][1]
            i += 1
        elif self.ins[i].m == "mov" and self.ins[i + 1].target == CHKSTK:
            self.frame = self.ins[i].ops[1][1]
            i += 2
        if texts[i:i + 3] != ["push ebx", "push esi", "push edi"]:
            raise Unsupported("nonstandard prologue")
        i += 3
        epilogue = len(texts) - 5
        if texts[epilogue:epilogue + 4] != ["pop edi", "pop esi", "pop ebx", "leave"] or not texts[-1].startswith("ret"):
            raise Unsupported("nonstandard epilogue")
        self.callee_pops = self.ins[-1].ops[0][1] if self.ins[-1].ops else 0
        self.epilogue_address = self.at(epilogue)
        self.back_jumps = collections.defaultdict(list)
        for j, ins in enumerate(self.ins):
            if ins.target is None or ins.m == "call":
                continue
            self.targets.add(ins.target)
            if ins.target <= ins.address:
                self.back_jumps[ins.target].insert(0, j)
            if ins.target == self.epilogue_address and ins.m == "jmp" and self.sets_eax(j - 1):
                self.returns_value = True
        for head, jumps in self.back_jumps.items():
            # `if (c) goto head;`: the jump back is skipped by the test in front of it, so it closes no loop.
            jumps[:] = [j for j in jumps if not (self.ins[j].m == "jmp" and self.is_jcc(j - 1) and self.ins[j - 1].target == self.at(j + 1))]
        self.back_jumps = collections.defaultdict(list, {head: jumps for head, jumps in self.back_jumps.items() if jumps})
        self.body = self.block(i, epilogue)
        if self.pushes:
            raise Unsupported("arguments left on the stack")
        self.name_held_values()
        self.fold_steps(self.body)
        return self

    def fold_steps(self, statements):
        """`t = n; n++; f(a[t]);` is `f(a[n++]);` when t lies among the compiler's temporaries."""
        shallowest = max(self.temps, default=None)
        if shallowest is None:
            return
        nodes = list(walk(self.body))
        uses = collections.Counter(node.v for node in nodes if node.op == "laddr")
        lists = [statements] + [part for node in nodes if isinstance(node.v, (list, tuple)) for part in ([node.v] if isinstance(node.v, list) else node.v)
                                if isinstance(part, list)]
        for body in lists:
            k = 0
            while k + 2 < len(body):
                copy, step, user = body[k:k + 3]
                k += 1
                if copy.op != "assign" or copy.v != "=" or step.op != "step" or copy.a[0].op != "laddr" or copy.a[0].v >= shallowest \
                        or uses[copy.a[0].v] != 2 or copy.a[1].op != "load" or not alike(copy.a[1].a[0], step.a[0]):
                    continue
                for node in walk([user]):
                    for position, part in enumerate(node.a):
                        if isinstance(part, Node) and part.op == "load" and alike(part.a[0], copy.a[0]):
                            node.a[position] = step
                            self.temps[copy.a[0].v] = 4
                            del body[k - 1:k + 1]
                            break
                    else:
                        continue
                    break

    def name_held_values(self):
        """Tell compiler temporaries from variables that are assigned inside a condition.

        The compiler puts its temporaries below every variable, so a value held above one is a variable.
        """
        nodes = list(walk(self.body))
        deepest = min((node.v for node in nodes if node.op == "laddr" and node.v not in self.temps), default=0)
        for node in nodes:
            if node.op != "held":
                continue
            value = node.a[0]
            if node.v > deepest:
                self.temps.pop(node.v, None)
                node.op, node.a, node.v = "cmp", [Node("assign", Node("laddr", v=node.v), value, v="="), const(0)], "!="
            else:
                node.op, node.a, node.v, node.size, node.signed = value.op, value.a, value.v, value.size, value.signed


# --------------------------------------------------------------------------
# C text
# --------------------------------------------------------------------------

def number(value):
    if -10 < value < 10:
        return str(value)
    return "%s0x%x" % ("-" if value < 0 else "", abs(value))


def walk(node):
    """Every node below (and including) a node or list of statements."""
    stack = [node]
    while stack:
        item = stack.pop()
        if isinstance(item, Node):
            yield item
            stack.extend(item.a)
            if item.op != "ref":
                stack.append(item.v)
        elif isinstance(item, (list, tuple)):
            stack.extend(item)


class Lines(list):
    """Output lines; each plain string added takes the alternatives rendered since the previous one."""

    def __init__(self, writer):
        super().__init__()
        self.writer = writer

    def append(self, text, node=None):
        line = Line(text)
        line.nodes, self.writer.touched = tuple(self.writer.touched), []
        line.node = node
        super().append(line)


class Line(str):
    """One line of C, with the statement it starts (or, for do-while, ends) and the nodes on it that have other spellings."""
    nodes, node = (), None


def bucket(name):
    """Bucket of a symbol in the compiler's 16-entry table; locals get their stack slots in bucket order."""
    value = 0
    for character in name:
        value = value * 4 + (value >> 7) + ord(character) & 0xffffffff
    return value & 15


class Writer:
    INTEGER = {1: "char", 2: "short", 4: "int"}

    def __init__(self, function):
        self.f = function
        self.choices, self.touched, self.keys = {}, [], {}
        self.oracle = function.session.oracle
        self.items, self.order, self.names, self.externs = None, [], {}, []
        self.narrow_returns, self.padding = set(), 0
        self.scan()

    # -- variables --

    def scan(self):
        self.slots, self.params, self.globals = {}, {}, {}
        for node in walk(self.f.body):
            if node.op in ("load", "assign", "step", "prestep", "fload", "fassign"):
                spot = node.a[0]
                floating = node.op in ("fload", "fassign")
                kind = (node.size, True if floating or node.op != "load" else node.signed, floating)
                if node.op != "load" and not floating:
                    kind = (node.size, None if node.signed else False, floating)
                if spot.op == "laddr":
                    self.slots.setdefault(spot.v, []).append(kind)
                elif spot.op == "addr":
                    self.globals.setdefault(spot.v, []).append(kind)
        for node in walk(self.f.body):
            if node.op == "laddr":
                self.slots.setdefault(node.v, [])
            elif node.op == "addr":
                self.globals.setdefault(node.v, [])
        direct = collections.Counter()
        total = collections.Counter()
        for node in walk(self.f.body):
            if node.op in ("load", "assign", "step", "prestep", "fload", "fassign") and node.a[0].op == "addr":
                direct[node.a[0].v] += 1
            if node.op == "addr":
                total[node.v] += 1
        self.scalar_globals = {}
        for va, kinds in self.globals.items():
            if kinds and direct[va] == total[va] and len({(k[0], k[2]) for k in kinds}) == 1:
                self.scalar_globals[va] = self.pick(kinds)
        self.temps = set(self.f.temps)
        positive = [offset for offset in self.slots if offset > 0]
        for offset in positive:
            base = 8 + (offset - 8) // 4 * 4
            self.params.setdefault(base, [])
            if offset == base:
                self.params[base] += self.slots[offset]
        self.locals = {}
        size = self.f.frame - sum(self.temps_size())
        for offset, kinds in self.slots.items():
            if -size <= offset < 0 or (offset < 0 and offset in self.f.temps):
                self.locals[offset] = self.pick(kinds) if kinds else None
        self.blocks = {node.a[0].v for node in walk(self.f.body) if node.op == "receive" and node.a[0].op == "laddr" and node.a[0].v in self.locals}
        for offset in self.blocks:
            self.locals[offset] = None
            for inside in range(1, 8):
                self.locals.pop(offset + inside, None)
        self.locals = dict(sorted(self.locals.items()))
        order = list(self.locals)
        for position, offset in enumerate(order):
            following = order[position + 1] if position + 1 < len(order) else 0
            kind = self.locals[offset]
            if kind is None or offset + kind[0] > following:
                self.locals[offset] = ("array", following - offset)
        for base, kinds in self.params.items():
            self.params[base] = self.pick(kinds) if kinds else (4, True, False)

    @staticmethod
    def pick(kinds):
        size, _, floating = max(kinds, key=lambda k: (k[0], k[2]))
        signs = [k[1] for k in kinds if k[0] == size and k[1] is not None]
        return (size, not signs or signs.count(True) >= signs.count(False), floating)

    def type_name(self, size, signed=True, floating=False):
        if floating:
            return {4: "float", 8: "double"}[size]
        return ("" if signed else "unsigned ") + self.INTEGER[size]

    def single(self):
        """Whether the frame is one 4-byte local, which needs no struct to pin it."""
        live = [kind for offset, kind in self.locals.items() if offset not in self.f.temps]
        return len(live) == 1 and live[0][0] == 4 and self.f.frame - sum(self.temps_size()) == 4

    def split(self):
        """Give every local a variable of its own instead of a field of _f. The order of the variables is then free."""
        size = self.f.frame - sum(self.temps_size())
        live = {offset: kind for offset, kind in self.locals.items() if offset not in self.f.temps and offset >= -size}
        starts = [offset for offset in live if offset % 4 == 0]
        if size <= 0 or size % 4 or not starts:
            return False
        self.items = {}
        if starts[0] > -size:
            self.items[-size] = ("array", starts[0] + size)
        for offset, following in zip(starts, starts[1:] + [0]):
            kind, extent = live[offset], following - offset
            taken = kind[1] if kind[0] == "array" else kind[0]
            if any(offset < other < following for other in live) or kind[0] == "array":
                kind = ("array", extent)
            elif extent > (taken + 3) // 4 * 4:
                self.items[offset + (taken + 3) // 4 * 4] = ("array", extent - (taken + 3) // 4 * 4)
            self.items[offset] = kind
        return self.arrange(sorted(self.items))

    def arrange(self, order):
        """Take a declaration order; names are chosen so that every variable keeps its oracle slot. False if impossible."""
        place = {offset: position for position, offset in enumerate(order)}
        wanted, current, previous = {}, 0, None
        for offset in sorted(order, reverse=True):
            # Within one bucket the variable declared last gets the slot nearest ebp.
            if previous is not None and place[offset] > place[previous]:
                current += 1
            wanted[offset], previous = current, offset
        if current > 15:
            return False
        self.names = {}
        for offset, place_wanted in wanted.items():
            base = "local_%x" % -offset
            self.names[offset] = next(name for name in [base] + [base + "_" + chr(97 + k) for k in range(16)] if bucket(name) == place_wanted)
        self.order = list(order)
        return True

    def variable(self, spot):
        """(name, kind) of the variable at an address node, or None. kind is a pick() tuple or ("array", size)."""
        if spot.op == "laddr":
            if spot.v > 0:
                base = 8 + (spot.v - 8) // 4 * 4
                return ("param_%d" % ((spot.v - 4) // 4), self.params[base]) if spot.v == base else None
            if self.items is not None:
                if spot.v in self.items and spot.v in self.locals:
                    return self.names[spot.v], self.items[spot.v]
                holder = max((offset for offset in self.items if offset <= spot.v), default=min(self.items))
                name = self.names[holder] if self.items[holder][0] == "array" else "(char *)&" + self.names[holder]
                return "(%s %s %s)" % (name, "+" if spot.v >= holder else "-", number(abs(spot.v - holder))), ("array", 0)
            if spot.v not in self.locals:
                return "((char *)&_f - %s)" % number(-spot.v - self.f.frame + sum(self.temps_size())), ("array", 0)
            name = "%slocal_%x" % ("" if self.single() else "_f.", -spot.v)
            return "((char *)&%s)" % name if spot.v in self.blocks else name, self.locals[spot.v]
        if spot.op == "addr":
            return "DAT_%08x" % spot.v, self.scalar_globals.get(spot.v, ("array", 0))
        return None

    def access(self, node, store=False):
        floating = node.op in ("fload", "fassign")
        found = self.variable(node.a[0])
        kind = (node.size, node.signed, floating)
        if found:
            name, declared = found
            if declared[0] != "array" and declared[2] == floating:
                if declared[0] == node.size and (store or floating or declared[1] == node.signed or node.size == 4):
                    return name
                if not store and not floating and declared[0] >= node.size:
                    key = self.keys.setdefault(("part", id(node.a[0])), Node("key", node.a[0]))
                    k = self.choose(key, 5)
                    if k == 4:
                        return "(%s & %s)" % (name, number((1 << 8 * node.size) - 1))
                    part = self.type_name(node.size, node.signed != bool(k % 2))
                    return ("*(%s *)&%s" if k > 1 else "(%s)%s") % (part, name)
        forms = self.subscripts(node.a[0], node.size)
        if forms:
            # The address node already keys the order of its sum, so the access has a key of its own.
            key = self.keys.setdefault(id(node.a[0]), Node("key", node.a[0]))
            k = self.choose(key, 1 + len(forms))
            if k:
                return self.subscripted(node.a[0], self.type_name(*kind), node.size, *forms[k - 1])
        return "*(%s *)%s" % (self.type_name(*kind), self.pointer(node.a[0]))

    def subscripts(self, spot, size):
        """Ways to write an access as an array element: (terms that become subscripts, position of the pinned one)."""
        parts = self.terms(spot)
        if len(parts) < 2:
            return []
        indexes = [part for part in parts if part.op not in ("laddr", "addr", "const") and scaled(part)[1] % size == 0
                   and (scaled(part)[1] > 1 or size == 1)]
        indexes.sort(key=lambda part: -scaled(part)[1])
        chains = []
        for count in range(min(3, len(indexes)), 0, -1):
            for chain in itertools.combinations(indexes, count):
                factors = [scaled(part)[1] for part in chain]
                if all(a > b and a % b == 0 for a, b in zip(factors, factors[1:])) and (count == 1 or factors[-1] == size):
                    chains.append(chain)
        return [(chain, pin) for pin in (None, 0, 1, 2) for chain in chains if pin is None or pin < len(chain)]

    def subscripted(self, spot, type_name, size, chain, pin):
        factors = [scaled(part)[1] for part in chain]
        rest = [part for part in self.terms(spot) if not any(part is index for index in chain)]
        inner = rest[0]
        for part in rest[1:]:
            inner = Node("bin", inner, part, v="+")
        # Choices are kept per node, so the address must be the same node every time it is written.
        inner = self.keys.setdefault((id(spot), *map(id, chain)), inner)
        pointer = self.pointer(inner)
        dimensions = [a // b for a, b in zip(factors, factors[1:])]
        if factors[-1] != size:
            dimensions.append(factors[-1] // size)
        cast = "%s (*)%s" % (type_name, "".join("[%d]" % count for count in dimensions)) if dimensions else type_name + " *"
        texts = []
        for position, part in enumerate(chain):
            index = scaled(part)[0]
            texts.append("[%s]" % (self.wrapped(index, 0, "[0]") if position == pin else self.expr(index)))
        return "((%s)%s)%s%s" % (cast, pointer, "".join(texts), "[0]" if factors[-1] != size else "")

    def base(self, spot):
        if spot.op == "laddr":
            if spot.v > 0:
                base = 8 + (spot.v - 8) // 4 * 4
                name = "&param_%d" % ((base - 4) // 4)
                return name if spot.v == base else "(char *)%s + %d" % (name, spot.v - base)
            name, kind = self.variable(spot)
            return name if kind[0] == "array" else "&" + name
        if spot.size == 0:
            return ("(char *)&DAT_%08x + 4" if spot.v - 4 in self.scalar_globals else "DAT_%08x + 4") % (spot.v - 4)
        return "&DAT_%08x" % spot.v if spot.v in self.scalar_globals else "DAT_%08x" % spot.v

    def terms(self, node):
        if node.op == "bin" and node.v == "+":
            return self.terms(node.a[0]) + self.terms(node.a[1])
        return [node]

    def pointer(self, node):
        parts = self.terms(node)
        bases = [p for p in parts if p.op in ("laddr", "addr")]
        if not bases:
            return "(%s)" % self.expr(node, 0)
        first = bases[0]
        rest = [p for p in parts if p is not first]
        text = self.base(first)
        if not rest:
            return "(%s)" % text if " " in text else text
        plain = not text.startswith("&") and " " not in text
        text = text if plain else "(char *)%s" % (text if " " not in text else "(%s)" % text)
        offset = None
        if first.op == "laddr" and first.v < 0 and self.items is None and not self.single() and self.locals.get(first.v, ("",))[0] == "array":
            offset = first.v + self.f.frame - sum(self.temps_size())
        return "(%s)" % self.sum(node, rest, text, offset)

    def choose(self, node, count):
        """Which spelling of a node to print; remembers that the current line has alternatives."""
        if count > 1:
            self.touched.append((node, count))
        choice = self.choices.get(id(node), 0)
        return choice if choice < count else 0

    def wrapped(self, node, level, style="+ 0"):
        """The same value in a folded no-op that moves the operand in the compiler's evaluation order."""
        if node.op == "mul":
            return "%s * %s" % (self.wrapped(node.a[0], 11, style if style == "[0]" else "+ 0"), number(node.v))
        if node.op == "shl":
            text = "(%s + 0) << %s" % (self.expr(node.a[0], 10), self.expr(node.a[1], 10))
            return "(%s)" % text if level > 9 else text
        if style == "* 1":
            return "%s * 1" % self.expr(node, 11)
        if style == "[0]" and node.op == "unsigned":
            inner = self.expr(node.a[0], 13)
            return "((&%s)[0] + 0u)" % inner if node.a[0].op == "load" and not inner.startswith("(") else "(%s + 0u)" % inner
        text = self.expr(node, 10)
        if style == "[0]" and node.op == "load" and not text.startswith("("):
            return "((&%s)[0] + 0)" % text
        return "(%s + 0)" % text

    @staticmethod
    def divisors(node, amount):
        """Factors of a product, smaller than the whole, that also divide a constant."""
        factor = abs(scaled(node)[1])
        return [part for part in range(2, min(factor, 65)) if factor % part == 0 and amount % part == 0]

    def grouped(self, node):
        """Whether the oracle adds up a group of terms before adding it to the rest."""
        return node.op == "bin" and node.v == "+" and (
            (node.a[1].op == "bin" and node.a[1].v == "+") or self.grouped(node.a[0]) or self.grouped(node.a[1]))

    def tree(self, node, head, flip, first=None):
        """A sum with the grouping the oracle uses. head is the text of the first address in it.

        The compiler flattens nested sums unless a cast to and from unsigned keeps a group apart.
        flip selects the order inside the groups (bit 0) and whether the cast is there (bit 1 clear).
        """
        first = first or next((part for part in self.terms(node) if head is not None and part.op in ("laddr", "addr")), node)
        if node is first and head is not None:
            return head
        if node.op != "bin" or node.v != "+":
            return self.expr(node, 11)
        left, right = node.a
        text = self.tree(right, head, flip, first)
        if right.op == "bin" and right.v == "+":
            if any(part is first for part in self.terms(right)) and head is not None:
                text = "(%s)" % text
            else:
                parts = [self.expr(part, 12) for part in self.terms(right)]
                parts = parts[::-1] if flip & 1 else parts
                text = "(%s)" % " + ".join(parts) if flip & 2 else "(int)((unsigned int)%s)" % " + ".join(parts)
        return "%s + %s" % (self.tree(left, head, flip, first), text)

    def scaled_shift(self, node, amount):
        """k * x + amount written as (x + amount / k) * k, or None."""
        base, factor = scaled(node)
        if factor == 1 or amount % factor:
            return None
        return "(%s %s %s) * %s" % (self.expr(base, 10), "-" if amount < 0 else "+", number(abs(amount // factor)), number(factor))

    def sum(self, node, parts, head, frame_offset=None):
        """Terms added in evaluation order, or one of the other orders and groupings that mean the same."""
        real = [part for part in parts if part.op != "const"]
        amount = sum(part.v for part in parts if part.op == "const")
        count = len(real)
        orders = list(itertools.permutations(range(count))) if count <= 5 else [tuple(range(count)), tuple(reversed(range(count)))]
        spellings = [(order, None, None) for order in orders]
        if count > 3:
            orders = [orders[0], orders[-1]]
        kept = [place for place, part in enumerate(parts) if part.op == "const"]
        if len(kept) > 1 and count <= 4:
            size, shift = sum(part.op != "const" for part in parts[:kept[-2]]), sum(part.v for part in parts[:kept[-1]] if part.op == "const")
            spellings[1:1] = [(order, pin, "kept") for pin in (None, "pin") for order in itertools.permutations(range(size))]
            # The constant can also belong to one index: (x - 6) * 3 + ... + 0x517
            spellings[1:1] = [(order, (k, flat), "kept") for flat in (True, False) for order in orders for k in range(count)
                              if scaled(real[k])[1] != 1 and shift % scaled(real[k])[1] == 0]
        nested = self.grouped(node)
        if nested:
            spellings[1:1] = [(orders[0], flip, "tree") for flip in (0, 1, 2, 3)]
        if amount:
            # k * x + c kept together while a smaller factor multiplies both: (x * 16 + 14) * 3
            spellings += [(order, (k, part), "part") for order in orders for k in range(count) for part in self.divisors(real[k], amount)]
        if head is not None and count > 1:
            spellings += [(order, None, "group") for order in orders]
        if amount:
            spellings += [(order, k, "shift") for order in orders for k in range(count)
                          if scaled(real[k])[1] != 1 and amount % scaled(real[k])[1] == 0]
        if count + (head is not None) > 1:
            spellings += [(order, k, "[0]") for order in orders for k in range(count)]
            spellings += [(order, k, "+ 0") for order in orders for k in range(count)]
            spellings += [(order, k, "* 1") for order in orders for k in range(count) if real[k].op not in ("mul", "shl")]
        if frame_offset is not None and count:
            spellings += [(order, None, "frame") for order in orders]
        if head is None and amount and count > 1:
            spellings += [(order, None, "middle") for order in orders]
        if head is not None and 1 < count < 5:
            # The address and one index added first: the other index is loaded after it.
            spellings += [(order, (size, pin), "anchor") for size in range(1, count) for order in (itertools.permutations(range(count)) if size > 1 else orders)
                          for pin in (True, False)]
        if head is None and 2 < count < 6 and not amount:
            # Every partial sum in a group of its own: the only spelling that fixes the order of all the terms.
            spellings[1:1] = [(order, None, "chain") for order in itertools.permutations(range(count))]
        if head is None and count > 1:
            spellings += [(order, pin, "whole") for order in orders for pin in (None, *order)]
        if 1 < count + (head is not None) and count < 6:
            # Some terms added up on their own; the constant stays where it is written.
            spellings += [(order, (size, place), "apart") for order in itertools.permutations(range(count)) for size in range(1, count + 1)
                          for place in ((0, 1, 2, 3) if amount else (0,)) if size + (place > 0) > 1 and (size < count or head is not None)
                          and not (place > 1 and size == 1)]
            spellings += [(order, (size, place, "pin"), "apart") for order in orders for size in range(1, count + 1)
                          for place in ((0, 2) if amount else (0,)) if size + (place > 0) > 1 and (size < count or head is not None)]
        if head is None and amount and parts[-1].op != "const":
            spellings.append((orders[0], None, "early"))
        order, chosen, style = spellings[self.choose(node, len(spellings))]
        if style == "early":
            text = "".join(" - %s" % number(-part.v) if part.op == "const" else " + " + self.expr(part, 11) for part in parts)
            return text[3:] if text.startswith(" + ") else "0" + text
        if style == "chain":
            text = "(%s)" % self.wrapped(real[order[0]], 11, "+ 0")
            for k in order[1:-1]:
                text = "(int)((unsigned int)%s + %s)" % (text, self.expr(real[k], 11))
            return "%s + %s" % (text, self.expr(real[order[-1]], 11))
        if style == "anchor":
            texts = [self.expr(real[k], 11) for k in order]
            size, pin = chosen
            texts[0] = "(%s)" % self.wrapped(real[order[0]], 11, "+ 0") if pin else texts[0]
            return "(int)((unsigned int)(int)%s + %s) + %s" % (head if " " not in head else "(%s)" % head, " + ".join(texts[:size]), " + ".join(texts[size:])) + (
                " %s %s" % ("-" if amount < 0 else "+", number(abs(amount))) if amount else "")
        if style == "whole":
            texts = [self.wrapped(real[k], 11, "+ 0") if k == chosen else self.expr(real[k], 11) for k in order]
            shift = " %s %s" % ("-" if amount < 0 else "+", number(abs(amount))) if amount else ""
            return "(int)((unsigned int)(%s) + %s%s)" % (texts[0], " + ".join(texts[1:]), shift)
        if style == "kept":
            # The compiler adds constants together unless one is inside a group of its own.
            inner = [part for part in parts[:kept[-2]] if part.op != "const"]
            shift = sum(part.v for part in parts[:kept[-1]] if part.op == "const")
            if chosen == "pin" and order:
                texts = ["(%s)" % self.wrapped(inner[order[0]], 11, "+ 0")] + [self.expr(inner[k], 11) for k in order[1:]]
                group = "(int)((unsigned int)%s %s %s)" % (" + ".join(texts), "-" if shift < 0 else "+", number(abs(shift)))
                others = [self.expr(part, 11) for part in parts[kept[-2]:] if part.op != "const"]
                return " + ".join(([head] if head is not None else []) + [group] + others + [number(parts[kept[-1]].v)])
            if chosen is not None and chosen != "pin":
                k, flat = chosen
                texts = [self.scaled_shift(real[position], shift) if position == k else self.expr(real[position], 11) for position in order]
                texts = texts if flat or count < 3 else [texts[0], "(%s)" % " + ".join(texts[1:])]
                return " + ".join(([head] if head is not None else []) + texts + [number(parts[kept[-1]].v)])
            group = "(int)((unsigned int)%s %s %s)" % (" + ".join(self.expr(inner[k], 11) for k in order), "-" if shift < 0 else "+", number(abs(shift)))
            others = [self.expr(part, 11) for part in parts[kept[-2]:] if part.op != "const"]
            return " + ".join(([head] if head is not None else []) + [group] + others + [number(parts[kept[-1]].v)])
        if style == "apart":
            size, place = chosen[:2]
            group = [self.expr(real[position], 11) for position in order[:size]]
            if len(chosen) > 2:
                group[0] = "(%s)" % self.wrapped(real[order[0]], 11, "+ 0")
            shift = " %s %s" % ("-" if amount < 0 else "+", number(abs(amount)))
            if place == 3:
                group[0] = "(%s%s)" % (group[0], shift)
            elif place:
                group[0 if place == 1 else -1] += shift
            others = [self.expr(real[position], 11) for position in order[size:]]
            group = "(int)((unsigned int)%s)" % " + ".join(group)
            return " + ".join(([head] if head is not None else []) + [group] + others) + (shift if amount and not place else "")
        if style == "tree":
            return self.tree(node, head, chosen)
        texts = []
        if style == "part":
            chosen, part = chosen
            base, factor = scaled(real[chosen])
        for position in order:
            if position != chosen:
                texts.append(self.expr(real[position], 11))
            elif style == "part":
                texts.append("(%s * %s %s %s) * %s" % (self.expr(base, 11), number(factor // part), "-" if amount < 0 else "+",
                                                      number(abs(amount // part)), number(part)))
            elif style == "shift":
                texts.append(self.scaled_shift(real[position], amount))
            else:
                texts.append(self.wrapped(real[position], 11, style))
        if style == "middle":
            texts[0] = "%s %s %s" % (texts[0], "-" if amount < 0 else "+", number(abs(amount)))
            return " + ".join(texts)
        inner = " + ".join(texts)
        rest = 0 if style in ("shift", "part") else amount
        if style == "frame":
            rest += frame_offset
        if rest:
            inner = "%s %s %s" % (inner, "-" if rest < 0 else "+", number(abs(rest))) if inner else number(rest)
        if head is None:
            return inner or "0"
        if style == "frame":
            return "&((char *)&_f)[%s]" % inner
        if style == "group":
            return "%s + (%s)" % (head, inner)
        if not inner:
            return head
        return "%s - %s" % (head, inner[1:]) if not real and inner.startswith("-") else "%s + %s" % (head, inner)

    def pair(self, node, symbol, left, right, level):
        """A commutative pair of operands, optionally with one operand's order pinned."""
        k = self.choose(node, 14 if symbol in "&|^" else 10) if not is_const(left) and not is_const(right) else 0
        if k >= 10:
            left, right = (right, left) if k > 11 else (left, right)
            first = self.wrapped(left, level, "[0]" if k % 2 else "+ 0")
            return "(%s | 0) %s %s" % (first, symbol, self.expr(right, level + 1))  # keeps an operand in front of a shift
        if k >= 5:
            left, right, k = right, left, k - 5
            symbol = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}.get(symbol, symbol)
        style = "[0]" if k > 2 else "+ 0"
        first = self.wrapped(left, level, style) if k in (2, 4) else self.expr(left, level)
        second = self.wrapped(right, level + 1, style) if k in (1, 3) else self.expr(right, level + 1)
        return "%s %s %s" % (first, symbol, second)

    def product(self, node):
        """a * b * c...: the compiler keeps the grouping, so every order is a spelling."""
        factors = [node.a[1]]
        while node.a[0].op == "bin" and node.a[0].v == "*":
            node_ = node.a[0]
            factors.insert(0, node_.a[1])
            node = node_
        return [node.a[0]] + factors

    def string(self, va):
        if self.oracle.section_name(va) not in (".data", ".rdata"):
            return None
        if len(self.oracle.uses(va)) > 1:  # each literal has its own place, so this is a variable that holds text
            return None
        data = self.oracle.read(va, 512)
        before = self.oracle.read(va - 1, 1)
        if not data or b"\0" not in data or (before and before != b"\0"):
            return None
        text = data.split(b"\0", 1)[0]
        if not text or any(not (32 <= byte < 127 or byte in (9, 10, 13)) for byte in text) or len(text) < 2:
            return None
        if self.oracle.find_data(text + b"\0") != va:
            return None
        escaped = text.decode("ascii").replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
        return '"%s"' % escaped

    # -- expressions --

    def expr(self, node, outer=0):
        text, level = self.render(node)
        return "(%s)" % text if level < outer else text

    def render(self, node):
        op = node.op
        if op == "const":
            return number(node.v), 14 if node.v >= 0 else 12
        if op == "fconst":
            return repr(node.v), 14
        if op in ("load", "fload"):
            text = self.access(node)
            return text, 14 if re.fullmatch(r"[\w.]+", text) else 12
        if op == "raw":
            return self.render(node.a[0])
        if op == "trunc":
            k = self.choose(node, 3)
            if k == 2:
                return "%s & %s" % (self.expr(node.a[0], 6), number((1 << 8 * node.size) - 1)), 6
            return "(%s%s)%s" % ("unsigned " if k else "", self.INTEGER[node.size], self.expr(node.a[0], 12)), 12
        if op == "sext":
            return "(%s)%s" % (self.INTEGER[node.size], self.expr(node.a[0], 12)), 12
        if op == "zext":
            return "(unsigned %s)%s" % (self.INTEGER[node.size], self.expr(node.a[0], 12)), 12
        if op == "hibyte":
            if node.v:
                return "(unsigned char)(((unsigned short)%s >> 8) & 0xff)" % self.expr(node.a[0], 12), 12
            return "%s >> 8" % self.expr(node.a[0], 9), 9
        if op == "unsigned":
            return "(unsigned int)%s" % self.expr(node.a[0], 12), 12
        if op == "cast":
            return "(%s)%s" % (node.v, self.expr(node.a[0], 12)), 12
        if op in ("addr", "laddr"):
            literal = self.string(node.v) if op == "addr" and node.size else None
            if literal and node.v not in self.scalar_globals and not self.globals.get(node.v):
                return "(int)" + literal, 12
            text = self.base(node)
            return "(int)" + (text if " " not in text else "(%s)" % text), 12
        if op == "mul":
            return "%s * %s" % (self.expr(node.a[0], 11), number(node.v)), 11
        if op == "shl":
            return "%s << %s" % (self.expr(node.a[0], 9), self.expr(node.a[1], 10)), 9
        if op == "and":
            if is_const(node.a[1]) and node.a[1].v in (0xFF, 0xFFFF) and self.choose(node, 2):
                return "(unsigned %s)%s" % ("char" if node.a[1].v == 0xFF else "short", self.expr(node.a[0], 12)), 12
            return self.pair(node, "&", node.a[0], node.a[1], 6), 6
        if op == "bin":
            if node.v == "+":
                parts = self.terms(node)
                if any(p.op in ("laddr", "addr") for p in parts):
                    return "(int)" + self.pointer(node), 12
                return self.sum(node, parts, None), 10
            level = PRECEDENCE[node.v]
            if node.v == ">>" and node.a[0].op == "unsigned" and self.choose(node, 2):
                return "(int)(%s >> %s)" % (self.expr(node.a[0], level), self.expr(node.a[1], level + 1)), 12
            factors = self.product(node) if node.v == "*" else []
            if len(factors) == 3:
                orders = list(itertools.permutations(factors))
                k = self.choose(node, 4 * len(orders) + 3)
                if k >= 3 * len(orders) + 3:
                    first, second, last = orders[k - 3 * len(orders) - 3]
                    return "(int)(%s * %s * (unsigned int)%s)" % (self.wrapped(first, 11, "[0]"), self.expr(second, 12), self.expr(last, 13)), 12
                if k >= 2 * len(orders) + 3:
                    first, second, last = orders[k - 2 * len(orders) - 3]
                    return "(int)((unsigned int)(%s) * %s) * %s" % (self.wrapped(first, 12, "+ 0"), self.expr(second, 13), self.expr(last, 13)), level
                if k >= 2 * len(orders):
                    # The casts keep the compiler from sorting all three factors together.
                    last = factors[k - 2 * len(orders)]
                    pair = [factor for factor in factors if factor is not last]
                    return "(int)((unsigned int)%s * %s) * %s" % tuple(self.expr(factor, 13) for factor in pair + [last]), level
                order = orders[k % len(orders)]
                if k >= len(orders):
                    return "%s * (%s * %s)" % tuple(self.expr(factor, 12) for factor in order), level
                return " * ".join(self.expr(factor, 12) for factor in order), level
            if node.v in "*^|":
                return self.pair(node, node.v, node.a[0], node.a[1], level), level
            k = self.choose(node, 5) if node.v == "-" and not any(is_const(side) for side in node.a) else 0
            if k == 4:
                return "(int)((unsigned int)%s - %s)" % (self.expr(node.a[0], 12), self.expr(node.a[1], 12)), 12
            sides = [self.wrapped(side, 11, "[0]") if k >> bit & 1 else self.expr(side, level + bit) for bit, side in enumerate(node.a)]
            return "%s %s %s" % (sides[0], node.v, sides[1]), level
        if op == "neg":
            base, factor = scaled(node.a[0])
            if factor != 1 and self.choose(node, 2):
                return "%s * %s" % (self.expr(base, 11), number(-factor)), 11
            return "-" + self.expr(node.a[0], 13), 12
        if op == "not":
            return "~" + self.expr(node.a[0], 13), 12
        if op == "cmp":
            return self.compare(node), PRECEDENCE[node.v]
        if op == "logic":
            level = PRECEDENCE[node.v]
            return "%s %s %s" % (self.expr(node.a[0], level if node.a[0].op != "logic" or node.a[0].v == node.v else 14), node.v,
                                 self.expr(node.a[1], level + 1 if node.a[1].op != "logic" else 14)), level
        if op == "block":
            return "*(struct block_%d *)%s" % (node.v, self.pointer(node.a[0])), 12
        if op == "comma":
            return ", ".join([self.expr(item, 1) if item.op == "call" else self.expr(item) for item in node.v] + [self.expr(node.a[0])]), -1
        if op == "lnot":
            return "!" + self.expr(node.a[0], 13), 12
        if op == "ternary":
            k = self.choose(node, 9 if self.clamped(node) else 3)
            if k > 2:
                return self.pinned_clamp(node, node.a[1 + (k - 3) % 2], (k - 3) // 2), 1
            arms = [self.expr(node.a[1], 2), self.expr(node.a[2], 1)]
            if k == 1:
                arms = ["(int)" + self.expr(arm, 12) for arm in node.a[1:]]
            elif k == 2:
                arms = ["(%s + 0)" % self.expr(arm, 10) for arm in node.a[1:]]
            return "%s ? %s : %s" % (self.expr(node.a[0], 2), arms[0], arms[1]), 1
        if op == "call":
            return self.call(node), 14
        if op == "assign":
            return self.assignment(node), 0
        if op == "fassign":
            return "%s = %s" % (self.access(node, store=True), self.expr(node.a[1])), 0
        if op in ("step", "prestep"):
            text = self.access(Node("load", node.a[0], size=node.size), store=True)
            text = "(%s)" % text if text.startswith("*") else text
            return (text + node.v, 13) if op == "step" else (node.v + text, 12)
        raise Unsupported("expression `%s`" % op)

    @staticmethod
    def clamped(node):
        """Whether a ternary picks one of the two values its condition compares."""
        cond = node.a[0]
        return cond.op == "cmp" and all(any(alike(arm, side) for side in cond.a) for arm in node.a[1:])

    def pinned_clamp(self, node, pinned, style):
        def text(operand, level):
            inner = self.expr(operand, 13)
            if alike(operand, pinned) and style:
                return self.wrapped(operand, level, "[0]" if style == 1 else "+ 0")
            if alike(operand, pinned) and operand.op == "load" and not inner.startswith("("):
                return "(&%s)[0]" % inner
            return self.expr(operand, level)

        cond, level = node.a[0], PRECEDENCE[node.a[0].v]
        if not cond.signed and pinned.op == "load":
            whole = "*(unsigned int *)%s" % self.pointer(pinned.a[0])
            sides = [whole if alike(side, pinned) else self.expr(side, 10) for side in (*cond.a, *node.a[1:])]
            return "%s %s %s ? %s : %s" % (sides[0], cond.v, *sides[1:])
        return "%s %s %s ? %s : %s" % (text(cond.a[0], level), cond.v, text(cond.a[1], level + 1), text(node.a[1], 2), text(node.a[2], 1))

    def compare(self, node):
        level = PRECEDENCE[node.v]
        left, right = node.a
        if node.signed and any(side.op == "bin" and side.v in "/%" and side.a[0].op == "unsigned" for side in node.a):
            sides = [Node("cast", side, v="int") if side.op == "bin" and side.v in "/%" and side.a[0].op == "unsigned" else side for side in node.a]
            left, right = self.keys.setdefault(("quotient", id(node)), sides)
        if not node.signed:
            left = self.keys.setdefault(("unsigned", id(node)), Node("unsigned", left)) if left.size == 4 else left
            if left.size != 4 and self.choose(self.keys.setdefault(("wide", id(node)), Node("key", node)), 2):
                left = self.keys.setdefault(("unsigned", id(node)), Node("unsigned", left))
        return self.pair(node, node.v, left, right, level)

    def call(self, node):
        name, pointer = node.v
        if pointer is not None:
            narrow = [argument.op == "raw" for argument in node.a]
            types = ", ".join(self.INTEGER[argument.size] if argument.op == "raw" else "int" for argument in node.a) if any(narrow) else ""
            types = types or ", ".join(["int"] * len(node.a)) if node.fast else types
            name = "(*(int (%s*)(%s))%s)" % ("__fastcall " if node.fast else "", types, self.expr(pointer, 12))
        arguments = []
        for argument in node.a:
            text = self.expr(argument, 1)
            arguments.append(text[5:] if text.startswith('(int)"') else text)
        return "%s(%s)" % (name, ", ".join(arguments))

    def assignment(self, node):
        target = self.access(Node("load", node.a[0], size=node.size, signed=node.signed), store=node.signed or node.size < 4)
        value = node.a[1]
        if not node.signed:
            target = "*(unsigned %s *)%s" % (self.INTEGER[node.size], self.pointer(node.a[0]))
        if value.op == "trunc" and node.size == value.size:
            value = value.a[0]
        if value.op == "load" and value.size < 4 and value.size == node.size:
            found = self.variable(value.a[0])
            if found and found[1][0] == 4 and not found[1][2]:
                return "%s %s %s" % (target, node.v, found[0])
        text = self.expr(value, 0)
        if node.v != "=" and self.choose(node, 2):
            text = "(int)(%s)" % text
        return "%s %s %s" % (target, node.v, text)

    # -- statements --

    def line(self, node):
        """The line of C that holds all of a statement's own expressions."""
        op = node.op
        if op == "assign":
            return self.assignment(node) + ";"
        if op == "fassign":
            return "%s = %s;" % (self.access(node, store=True), self.expr(node.a[1]))
        if op in ("step", "call"):
            return self.expr(node) + ";"
        if op == "copy":
            self.f.structs.add(node.v)
            return "*(struct block_%d *)%s = *(struct block_%d *)%s;" % (node.v, self.pointer(node.a[0]), node.v, self.pointer(node.a[1]))
        if op == "fill":
            self.f.fills = True
            return "memset(%s, 0, %s);" % (self.pointer(node.a[0]), number(node.v))
        if op == "receive" and self.items is None and node.a[0].op == "laddr" and node.a[0].v in self.blocks and self.locals[node.a[0].v] == ("array", 8):
            return "_f.local_%x = %s;" % (-node.a[0].v, self.expr(node.a[1]))
        if op == "receive":
            return "*(struct block_8 *)%s = %s;" % (self.pointer(node.a[0]), self.expr(node.a[1]))
        if op == "return":
            return "return %s;" % self.expr(node.a[0]) if node.a else "return;"
        if op == "if":
            return "if (%s) {" % self.expr(node.a[0])
        if op == "while":
            return "while (%s) {" % (self.expr(node.a[0]) if node.a[0] is not None else "1")
        if op == "dowhile":
            return "} while (%s);" % self.expr(node.a[0])
        if op == "for":
            start, condition, step, _ = node.v
            return "for (%s; %s; %s) {" % (self.expr(start) if start else "", self.expr(condition) if condition else "",
                                           ", ".join(self.expr(item) for item in step))
        if op == "switch":
            return "switch (%s) {" % self.expr(node.a[0])
        raise Unsupported("statement `%s`" % op)

    def statements(self, nodes, depth):
        pad = "  " * depth
        lines = Lines(self)
        for position, node in enumerate(nodes):
            op = node.op
            if op == "label":
                if node.v in self.f.gotos:
                    lines.append("LAB_%08x:" % node.v)
                    lines.append(pad + ";")
            elif op == "case":
                lines.append("  " * (depth - 1) + node.v)
                if node is nodes[-1]:
                    lines.append(pad + ";")
            elif op == "blank":
                lines.append(pad + ";")
            elif op in ("break", "continue"):
                lines.append(pad + op + ";")
            elif op == "goto":
                following = nodes[position + 1] if position + 1 < len(nodes) else None
                twice = following is not None and following.op == "goto" and following.v == node.v
                lines.append(pad + ("{ goto LAB_%08x; }" if twice else "goto LAB_%08x;") % node.v)  # of two in a row the compiler drops one
            elif op == "if":
                then, other = node.v
                lines.append(pad + self.line(node), node)
                lines += self.statements(then, depth + 1)
                lines.append(pad + "}")
                if other is not None:
                    lines.append(pad + "else {")
                    lines += self.statements(other, depth + 1)
                    lines.append(pad + "}")
            elif op in ("while", "for", "switch"):
                lines.append(pad + self.line(node), node)
                lines += self.statements(node.v[3] if op == "for" else node.v, depth + 1)
                lines.append(pad + "}")
            elif op == "dowhile":
                lines.append(pad + "do {")
                lines += self.statements(node.v, depth + 1)
                lines.append(pad + self.line(node), node)
            else:
                lines.append(pad + self.line(node), node)
        return lines

    def frame(self):
        """Packed struct that puts every local at its oracle offset."""
        if self.items is not None:
            return ["  char %s[%d];" % (self.names[offset], self.items[offset][1]) if self.items[offset][0] == "array"
                    else "  %s %s;" % (self.type_name(*self.items[offset]), self.names[offset]) for offset in self.order]
        size = self.f.frame - sum(self.temps_size())
        live = {offset: kind for offset, kind in self.locals.items() if offset not in self.f.temps}
        if size <= 0:
            return []
        if self.single():
            return ["  %s local_%x;" % (self.type_name(*kind), -offset) for offset, kind in live.items()]
        fields, cursor, pads = [], -size, 0
        for offset, kind in live.items():
            if offset < cursor:
                raise Unsupported("local at ebp-0x%x lies among compiler temporaries" % -offset)
            if offset > cursor:
                pads += 1
                fields.append("    char pad_%d[%d];" % (pads, offset - cursor))
            if offset in self.blocks and kind == ("array", 8):
                fields.append("    struct block_8 local_%x;" % -offset)
                cursor = offset + 8
            elif kind[0] == "array":
                fields.append("    char local_%x[%d];" % (-offset, kind[1]))
                cursor = offset + kind[1]
            else:
                fields.append("    %s local_%x;" % (self.type_name(*kind), -offset))
                cursor = offset + kind[0]
        if cursor < 0:
            pads += 1
            fields.append("    char pad_%d[%d];" % (pads, -cursor))
        return ["#pragma pack(push, 1)", "  struct {"] + fields + ["  } _f;", "#pragma pack(pop)"]

    def narrow_results(self):
        """Functions of the game with a result that is used as a signed byte; they may be declared to return one."""
        names = {child.v[0] for node in walk(self.f.body) if node.op in ("sext", "trunc") and node.size == 1 for child in node.a if child.op == "call"}
        return names & set(self.f.functions)

    def temps_size(self):
        return self.f.temps.values()

    def prototypes(self):
        lines = []
        for table in (self.f.functions, self.f.imports):
            for name, entry in sorted(table.items()):
                if name == "FUN_%08x" % self.f.va:
                    continue
                counts = {len(call.a) for call in entry["calls"]}
                result = "char" if name in self.narrow_returns else "double" if entry["double"] else "struct block_8" if entry.get("struct") else "int"
                narrow = {}
                for call in entry["calls"]:
                    for position, argument in enumerate(call.a):
                        if argument.op == "raw":
                            narrow[position] = self.INTEGER[argument.size]
                parameters = ""
                if narrow and len(counts) > 1 and not entry["stdcall"] and max(narrow) < min(counts):
                    parameters = ", ".join(narrow.get(position, "int") for position in range(max(narrow) + 1)) + ", ..."
                if entry["stdcall"] or entry["fast"] or (narrow and len(counts) == 1):
                    parameters = ", ".join(narrow.get(position, "int") for position in range(max(counts))) or "void"
                lines.append("%s%s %s%s(%s);" % ("__declspec(dllimport) " if entry["dll"] else "extern ", result,
                                                 "__stdcall " if entry["stdcall"] else "__fastcall " if entry["fast"] else "", name, parameters))
        return lines

    def source(self):
        body = self.statements(self.f.body, 1)
        text = "\n".join(body)
        used = set(re.findall(r"DAT_([0-9a-f]{8})", text))
        lines = ["// MATCH: todo",
                 "// Oracle function at virtual address 0x%08x. Written by tools/match_decomp.py from the oracle's instructions." % self.f.va, ""]
        rank = {name: position for position, name in enumerate(self.externs)}
        self.externs = sorted(used, key=lambda name: (rank.get(name, -1), name))
        for name in self.externs:
            va = int(name, 16)
            kind = self.scalar_globals.get(va)
            lines.append("extern %s DAT_%s;" % (self.type_name(*kind), name) if kind else "extern char DAT_%s[];" % name)
        for size in sorted(self.f.structs):
            lines.append("struct block_%d { char bytes[%d]; };" % (size, size))
        if self.f.fills:
            lines += ["void *memset(void *, int, unsigned int);", "#pragma intrinsic(memset)"]
        lines += self.prototypes()
        if self.padding:
            lines.append("// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.")
            lines += ["extern int unused_%d;" % k for k in range(1, self.padding + 1)]
        count = max([(base - 4) // 4 for base in self.params], default=0)
        convention = ""
        if self.f.callee_pops:
            convention, count = "__stdcall ", self.f.callee_pops // 4
        parameters = ", ".join("%s param_%d" % (self.type_name(*self.params.get(4 + 4 * k, (4, True, False))), k) for k in range(1, count + 1))
        lines += ["", "%s %sFUN_%08x(%s)" % ("struct block_8" if self.f.returns_struct else self.INTEGER[self.f.return_size] if self.f.returns_value else "void", convention, self.f.va, parameters or "void"), "{"]
        lines += self.frame()
        self.head = list(lines)
        lines += [""] + body + ["}", ""]
        self.alternatives = {number_: line.nodes for number_, line in enumerate(lines, 1) if getattr(line, "nodes", ())}
        self.placed = {number_: line.node for number_, line in enumerate(lines, 1) if getattr(line, "node", None) is not None}
        return "\n".join(lines)


# --------------------------------------------------------------------------
# Command line
# --------------------------------------------------------------------------

def stdcall_arity():
    """Argument counts of Windows functions, from the decorated names in the compiler's import libraries."""
    root = next((match.ROOT / entry for entry in match.load_config()["original"]["search"] if (match.ROOT / entry).is_dir()), None)
    arity = {"WinGBitBlt": 8, "WinGCreateBitmap": 3, "WinGCreateDC": 0, "WinGGetDIBPointer": 2,
             "WinGRecommendDIBFormat": 1, "WinGSetDIBColorTable": 4, "WinGStretchBlt": 10}
    if root is None:
        return arity
    for library in list(root.glob("LIB/*.LIB")) + list(root.glob("lib/*.lib")):
        for name, size in re.findall(rb"(?<![\w?@])_(\w+)@(\d+)", library.read_bytes()):
            arity.setdefault(name.decode(), int(size) // 4)
    return arity


def decompile(session, va, stdcall, ternaries=True, nested_ifs=True, chosen_values=False):
    try:
        writer = Writer(Decompiler(session, va, stdcall, ternaries, nested_ifs, chosen_values).run())
        writer.source()
        return writer
    except Unsupported:
        if not ternaries:
            raise
        return decompile(session, va, stdcall, False, nested_ifs, chosen_values)


def readings(session, va, stdcall):
    """The different ways to read a function's control flow: [(source, function that decompiles it again)]."""
    found, problem = {}, None
    for nested_ifs, chosen_values in ((True, False), (False, False), (True, True)):
        def again(nested_ifs=nested_ifs, chosen_values=chosen_values):
            return decompile(session, va, stdcall, nested_ifs=nested_ifs, chosen_values=chosen_values)
        try:
            found.setdefault(again().source(), again)
        except Unsupported as reason:
            problem = problem or reason
    if not found:
        raise problem
    return list(found.items())


JUMP = re.compile(r"(j\w+|call) 0x[0-9a-f]+$")


def slot_text(instruction):
    """Instruction text for comparison. The frame is pinned, so stack slots count; only jump targets are masked."""
    return JUMP.sub(r"\1", instruction[2])


def line_differences(session, paths, va):
    """{path: (total masked differences, {line: differences}) or None} from line-number builds."""
    results = {}
    for start in range(0, len(paths), 20):
        _, _, compiled = match.compile_sources(paths[start:start + 20], extra_flags=["/Zd"], cache="obj-decomp-zd")
        for path, outcome in compiled.items():
            results[path] = None
            if isinstance(outcome, str):
                continue
            data = outcome.read_bytes()
            linked, target, name = match_debug.linked_function(session, data, va)
            if linked is None:
                continue
            lines, total = match_debug.attribute_lines(linked, target, va, match_debug.line_table(data, name), slot_text)
            results[path] = (total, {line: entry["bad"] + sum(1 for item in entry["diff"] if item[0] == "-")
                                     for line, entry in lines.items() if entry["bad"] or entry["diff"]})
    return results


def trial_builds(session, va, writer, settings):
    """Line differences for several settings of a writer: [(total, {line: differences}) or None]."""
    folder = WORK / "refine"
    folder.mkdir(parents=True, exist_ok=True)
    paths = []
    for index, apply in enumerate(settings):
        apply()
        path = folder / ("rf_%08x_%02d.c" % (va, index))
        path.write_text(writer.source(), encoding="ascii")
        paths.append(path)
    results = line_differences(session, paths, va)
    for path in paths:
        path.unlink()
    return [results[path] for path in paths]


SYMBOL = re.compile(r"\b(?:local_[0-9a-f]+(?:_[a-p])?|DAT_[0-9a-f]{8})\b")


def reorder(session, va, writer, rounds=10, width=48):
    """Find the declaration order of locals and globals from the lines whose operands load in the wrong order.

    Of two operands of one kind the compiler loads the symbol declared last,
    whatever order the expression is written in.
    """
    def setting(order, externs):
        def apply():
            writer.arrange(order)
            writer.externs = list(externs)
        return apply

    def moved(sequence, x, y):
        """Both ways to put x behind y, or y behind x, whichever it is not now."""
        first, last = sorted((sequence.index(x), sequence.index(y)))
        early = sequence[:first] + sequence[first + 1:last + 1] + [sequence[first]] + sequence[last + 1:]
        late = sequence[:first] + [sequence[last]] + sequence[first:last] + sequence[last + 1:]
        return [early, late] if early != late else [early]

    writer.source()
    best = (list(writer.order), list(writer.externs))
    state = trial_builds(session, va, writer, [setting(*best)])[0]
    for _ in range(rounds):
        if state is None or not state[0]:
            break
        setting(*best)()
        text = writer.source().split("\n")
        offsets = {name: offset for offset, name in writer.names.items()}
        pairs = collections.OrderedDict()
        for line in sorted(state[1], key=lambda line: -state[1][line]):
            symbols = list(dict.fromkeys(SYMBOL.findall(text[line - 1])))
            for x, y in itertools.combinations(symbols, 2):
                if x in offsets and y in offsets:
                    pairs[("local", offsets[x], offsets[y])] = line
                elif x.startswith("DAT_") and y.startswith("DAT_"):
                    pairs[("global", x[4:], y[4:])] = line
        options, moves = [], []
        for (kind, x, y), line in pairs.items():
            if kind == "local":
                found = [(order, best[1]) for order in moved(best[0], x, y)]
            else:
                found = [(best[0], externs) for externs in moved(best[1], x, y)[:1]] if x in best[1] and y in best[1] else []
            for which, option in enumerate(found):
                if writer.arrange(option[0]):
                    options.append(option)
                    moves.append((kind == "global", x, y, which))
        options, moves = options[:width], moves[:width]
        if not options:
            break
        outcomes = trial_builds(session, va, writer, [setting(*option) for option in options])
        ranked = sorted((outcome[0], index) for index, outcome in enumerate(outcomes) if outcome is not None and outcome[0] < state[0])
        if not ranked:
            break
        # Moves that help on their own usually help together: try the best one, the best two, and so on.
        start, combined, current = best, [options[ranked[0][1]]], options[ranked[0][1]]
        for _, index in ranked[1:]:
            side, x, y, which = moves[index]
            if (current[side].index(x) < current[side].index(y)) != (start[side].index(x) < start[side].index(y)):
                continue
            changed = list(current)
            changed[side] = moved(current[side], x, y)[which if len(moved(current[side], x, y)) > which else 0]
            if writer.arrange(changed[0]):
                current = tuple(changed)
                combined.append(current)
        best, state = combined[0], outcomes[ranked[0][1]]
        if len(combined) > 1:
            for option, outcome in zip(combined[1:], trial_builds(session, va, writer, [setting(*option) for option in combined[1:]])):
                if outcome is not None and outcome[0] < state[0]:
                    best, state = option, outcome
    setting(*best)()
    return state


def shifted(session, va, writer, width=40, spellings=30):
    """Try unused declarations in front of the function; returns whether some number of them makes it exact.

    The declarations and the spelling of the wrong line decide the order together, so other spellings get a shorter search.
    """
    folder = WORK / "refine"
    folder.mkdir(parents=True, exist_ok=True)
    chosen = writer.choices
    writer.choices, writer.padding = {}, 0
    path = folder / ("pad_%08x.c" % va)
    path.write_text(writer.source(), encoding="ascii")
    state = line_differences(session, [path], va)[path]
    nodes = [writer.placed[line] for line in (state[1] if state else ()) if line in writer.placed and writer.placed[line].op != "switch"]
    others = [choices for node in nodes[:2] for choices, _ in match_spell.variants(writer, node, {}, spellings)]
    trials = [(choices, count) for choices in (chosen, {}) for count in range(1, width + 1)]
    trials += [(choices, count) for choices in others for count in range(1, 13)]
    for start in range(0, len(trials), 2 * width):
        paths = []
        for index, (choices, count) in enumerate(trials[start:start + 2 * width]):
            writer.choices, writer.padding = dict(choices), count
            paths.append(folder / ("pad_%08x_%d.c" % (va, index)))
            paths[-1].write_text(writer.source(), encoding="ascii")
        results = line_differences(session, paths, va)
        for path in paths:
            path.unlink()
        for (choices, count), path in zip(trials[start:], paths):
            if results[path] is not None and results[path][0] == 0:
                writer.choices, writer.padding = dict(choices), count
                return True
    writer.choices, writer.padding = chosen, 0
    return False


def hidden_cases(session, va, writer, width=60):
    """Find a `case` that does nothing beside the ones the tests name.

    The compiler tests the middle value first, counting cases that do the same as
    no case at all, though it writes no test for them. Returns whether the function became exact.
    """
    for switch in [node for node in walk(writer.f.body) if node.op == "switch"]:
        body = switch.v
        values = sorted(int(node.v[5:-1], 0) for node in body if node.op == "case" and node.v != "default:")
        if len(values) < 4 or any(node.v == "default:" for node in body if node.op == "case"):
            continue
        extra = [value for value in sorted({value + 1 for value in values} | {values[0] - 1}) if value not in values and value >= 0][:width]
        folder = WORK / "refine"
        folder.mkdir(parents=True, exist_ok=True)
        paths = []
        for value in extra:
            body += [Node("blank"), Node("case", v="case %s:" % number(value))]
            paths.append(folder / ("hc_%08x_%x.c" % (va, value)))
            paths[-1].write_text(writer.source(), encoding="ascii")
            del body[-2:]
        results = line_differences(session, paths, va)
        for value, path in zip(extra, paths):
            path.unlink()
            if results[path] is not None and results[path][0] == 0:
                body += [Node("blank"), Node("case", v="case %s:" % number(value))]
                return True
    return False


def evaluate(session, sources, tag="run"):
    """Compile {va: source}; returns {va: (exact, masked differences, problem text)}."""
    folder = WORK / tag
    folder.mkdir(parents=True, exist_ok=True)
    paths = {}
    for va, source in sources.items():
        path = folder / ("dc_%08x.c" % va)
        path.write_text(source, encoding="ascii")
        paths[path] = va
    session.fast_eval = True
    _, _, report = session.evaluate_sources(sorted(paths), cache="obj-decomp-" + tag)
    results = {}
    for path, va in paths.items():
        entry = report[path]
        if entry["error"]:
            results[va] = (False, None, entry["error"].splitlines()[0])
            continue
        found = next((f for f in entry["functions"] if f["va"] == va), None)
        if found is None:
            results[va] = (False, None, "function missing from object")
        else:
            results[va] = (found["exact"], found["masked_differences"], "; ".join(found["problems"][:2]))
    return results


def attempt(targets, tag, refining=0):
    """Decompile, compile and compare some functions; returns ({va: source}, {va: result}, {va: failure})."""
    global _WORKER
    if _WORKER is None:
        _WORKER = (match.Session(), stdcall_arity())
    session, stdcall = _WORKER
    options, sources, failures = {}, {}, {}
    for va in targets:
        try:
            options[va] = readings(session, va, stdcall)
        except (Unsupported, match_masm.Unsupported) as problem:
            failures[va] = "unsupported: %s" % problem
        except (KeyError, IndexError, AttributeError, TypeError, struct.error, RecursionError, ValueError) as problem:
            failures[va] = "internal: %s %s" % (type(problem).__name__, problem)
    results = {}
    for turn in range(max(map(len, options.values()), default=0)):
        batch = {va: found[turn][0] for va, found in options.items() if len(found) > turn}
        for va, state in evaluate(session, batch, tag).items():
            if va not in results or (not results[va][0] and state[1] is not None and (results[va][1] is None or state[1] < results[va][1])):
                results[va], sources[va], options[va][0] = state, batch[va], options[va][turn]
    again_from = {va: found[0][1] for va, found in options.items()}
    again, separate = {}, {}
    for va, state in results.items():
        if not state[0] and state[1] is not None and state[1] <= refining:
            try:
                packed = again_from[va]()
                left = match_spell.respell(session, va, packed, WORK / "refine")
                if left is not None and state[1] < 60 and not evaluate(session, {va: packed.source()}, tag)[va][0]:
                    if not (left == 0 and hidden_cases(session, va, packed)) and state[1] < 10:
                        shifted(session, va, packed)
                source = packed.source()
                if packed.narrow_results():
                    typed = again_from[va]()
                    typed.narrow_returns = typed.narrow_results()
                    match_spell.respell(session, va, typed, WORK / "refine")
                    candidates = {name: evaluate(session, {va: some.source()}, tag + name)[va] for name, some in (("int", packed), ("char", typed))}
                    if candidates["char"][0] or (candidates["char"][1] is not None and candidates["char"][1] < candidates["int"][1]):
                        source = typed.source()
                if source != sources[va]:
                    again[va] = source
                plain = again_from[va]()
                if plain.split():
                    reorder(session, va, plain)
                    match_spell.respell(session, va, plain, WORK / "refine")
                    separate[va] = plain.source()
            except (Unsupported, KeyError, IndexError, AttributeError, TypeError, ValueError) as problem:
                results[va] = (state[0], state[1], "search stopped: %s %s" % (type(problem).__name__, problem))
    for improved in (again, separate):
        for va, state in (evaluate(session, improved, tag) if improved else {}).items():
            if not results[va][0] and (state[0] or (state[1] is not None and state[1] < results[va][1])):
                sources[va], results[va] = improved[va], state
    return sources, results, failures


_WORKER = None


def attempt_all(targets, tag, workers=None, refining=0, finished=None):
    """attempt() over many functions, in batches shared between processes.

    finished(sources, results) is called as each batch completes, so a long run
    keeps what it has already found.
    """
    workers = workers or min(10, max(1, (os.cpu_count() or 2) // 2))
    # The search takes minutes on a large function, so those must not queue behind each other in one batch.
    size = 10 if len(targets) > 40 and not refining else 1
    batches = [targets[start:start + size] for start in range(0, len(targets), size)]
    sources, results, failures = {}, {}, {}

    def collect(part):
        sources.update(part[0])
        results.update(part[1])
        failures.update(part[2])
        if finished:
            finished(part[0], part[1])

    if len(batches) < 2 or workers < 2:
        for batch in batches:
            collect(attempt(batch, tag, refining))
    else:
        with concurrent.futures.ProcessPoolExecutor(max_workers=min(workers, len(batches))) as pool:
            for job in concurrent.futures.as_completed([pool.submit(attempt, batch, tag, refining) for batch in batches]):
                collect(job.result())
    return sources, results, failures


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("targets", nargs="*")
    parser.add_argument("--show", action="store_true", help="print the C instead of saving it")
    parser.add_argument("--measure", action="store_true", help="accuracy over functions that already have exact C; writes nothing")
    parser.add_argument("--sample", type=int, default=1, help="with --measure, use one function in N")
    parser.add_argument("--workers", type=int, help="processes to use (default: up to 10, at most half the processors)")
    parser.add_argument("--quick", action="store_true", help="skip the search over alternative spellings")
    parser.add_argument("--refine", type=int, default=600, help="search spellings only below this many masked differences (default 600)")
    parser.add_argument("--partials", action="store_true", help="save results with fewer masked differences than the existing partial")
    parser.add_argument("--list", action="store_true", help="print one line per function")
    arguments = parser.parse_args(argv)
    session = match.Session()
    existing = {}
    for path in match.source_files():
        for va in match.defined_function_vas([path]):
            existing[va] = path
    exact = {va for va, path in existing.items() if "MATCH: exact" in path.read_text(encoding="utf-8", errors="replace")[:200]}
    measured = {va for va in exact if va // 16 % arguments.sample == 0}
    if arguments.targets:
        targets = [match.parse_va(text) for text in arguments.targets]
    elif arguments.measure:
        targets = sorted(va for va in session.game_functions() if va in measured)
    else:
        targets = sorted(va for va in session.game_functions() if va not in exact)
    tag = "measure" if arguments.measure else "run"
    keep = not (arguments.measure or arguments.show)
    sizes = {va: len(match.oracle_extent(session.oracle, session.inventory, va)) for va in targets}
    sources, results, failures = attempt_all(
        sorted(targets, key=sizes.get), tag, arguments.workers, -1 if arguments.quick else arguments.refine,
        (lambda some, states: save(some, states, existing, exact, arguments.partials)) if keep else None)
    if arguments.show:
        for va in targets:
            print(sources.get(va) or failures[va])
    report(session, targets, results, failures, arguments.list or bool(arguments.targets))
    return 0


def report(session, targets, results, failures, detail):
    sizes = {va: len(match.oracle_extent(session.oracle, session.inventory, va)) for va in targets}
    if detail:
        for va in targets:
            state = results.get(va)
            text = failures.get(va) or ("EXACT" if state[0] else "error: " + state[2] if state[1] is None else "%d masked differences %s" % (state[1], state[2]))
            print("0x%08x %6d  %s" % (va, sizes[va], text))
    good = [va for va, state in results.items() if state[0]]
    print("exact %d of %d functions, %d of %d bytes; not decompiled %d, compile errors %d" % (
        len(good), len(targets), sum(sizes[va] for va in good), sum(sizes.values()), len(failures), sum(1 for s in results.values() if s[1] is None)))


def save(sources, results, existing, exact, partials):
    for va, state in sorted(results.items()):
        if va in exact or state[1] is None:
            continue
        path = existing.get(va, match.SRC / ("fn_%08x.c" % va))
        source = sources[va]
        if state[0]:
            path.write_text(source.replace("// MATCH: todo", "// MATCH: exact", 1), encoding="ascii")
        elif partials:
            previous = match.stamped_differences(path) if path.is_file() else None
            if path.is_file() and (previous is None or previous <= state[1]):
                continue
            path.write_text(source.replace("// MATCH: todo", "// MATCH: partial (%d differ)" % state[1], 1), encoding="ascii")
        else:
            continue
        print("wrote %s: %s" % (path.name, "EXACT" if state[0] else "%d masked differences" % state[1]), flush=True)


if __name__ == "__main__":
    raise SystemExit(main())
