"""Write C automatically for the simplest oracle functions and keep only exact matches.

Handles straight-line functions with no local variables: sequences of calls,
assignments of constants or parameters to globals, and one return. Every
proposal is compiled and compared by ``tools/match.py``; a file is kept only
when the result is EXACT, so a wrong guess costs nothing. Addresses are
virtual addresses.

    python tools/match_auto.py            # try every function that has no source yet
    python tools/match_auto.py 0x407550   # try specific functions
"""
import bisect
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import match

PROLOGUE = ["push ebp", "mov ebp, esp", "push ebx", "push esi", "push edi"]
EPILOGUE = ["pop edi", "pop esi", "pop ebx", "leave", "ret"]
SIZES = {"dword": "int", "word": "short", "byte": "char"}


class Unsupported(Exception):
    pass


class Lifter:
    def __init__(self, session, va):
        self.session = session
        self.oracle = session.oracle
        self.va = va
        self.globals = {}
        self.functions = set()
        self.imports = {}
        self.runtime = set()
        self.parameters = 0
        self.statements = []

    def relocated(self, address, raw):
        sites = self.oracle.relocation_sites()
        index = bisect.bisect_left(sites, address)
        return index < len(sites) and sites[index] < address + len(raw)

    def global_name(self, value, kind):
        if self.oracle.section_name(value) not in (".bss", ".data", ".rdata"):
            raise Unsupported("address 0x%08x is not data" % value)
        if self.globals.setdefault(value, kind) != kind:
            raise Unsupported("global used with two sizes")
        return "DAT_%08x" % value

    def parameter(self, offset):
        if offset < 8 or offset % 4:
            raise Unsupported("unexpected frame offset")
        index = (offset - 8) // 4 + 1
        self.parameters = max(self.parameters, index)
        return "a%d" % index

    def address_value(self, value):
        if value in self.session.inventory:
            self.functions.add(value)
            return "FUN_%08x" % value
        text = self.oracle.c_string(value, 200)
        if text is not None and self.oracle.section_name(value) == ".data":
            return json.dumps(text)
        return "&" + self.global_name(value, "int")

    def lift(self):
        code = match.oracle_extent(self.oracle, self.session.inventory, self.va)
        lines = match.disassemble(code, self.va)
        texts = [text for _, _, text in lines]
        if texts[:5] != PROLOGUE or texts[-5:] != EPILOGUE:
            raise Unsupported("has local variables or an unusual frame")
        body = lines[5:-5]
        exit_address = lines[-5][0]
        pending, eax, last_call, index = [], None, None, 0
        while index < len(body):
            address, raw, text = body[index]
            index += 1
            found = re.fullmatch(r"push (0x[0-9a-f]+|\d+)", text)
            if found:
                value = int(found[1], 0)
                pending.append(self.address_value(value) if self.relocated(address, raw) else immediate(value, raw))
                continue
            if text == "push eax" and eax is not None:
                pending.append(eax)
                eax = None
                continue
            found = re.fullmatch(r"mov eax, dword ptr \[ebp \+ (0x[0-9a-f]+|\d+)\]", text)
            if found:
                eax = self.parameter(int(found[1], 0))
                continue
            found = re.fullmatch(r"lea eax, \[ebp \+ (0x[0-9a-f]+|\d+)\]", text)
            if found:
                eax = "&" + self.parameter(int(found[1], 0))
                continue
            found = re.fullmatch(r"mov eax, dword ptr \[(0x[0-9a-f]+)\]", text)
            if found:
                eax = self.global_name(int(found[1], 16), "int")
                continue
            found = re.fullmatch(r"mov eax, (0x[0-9a-f]+|\d+)", text)
            if found:
                value = int(found[1], 0)
                eax = "(int)" + self.address_value(value) if self.relocated(address, raw) else immediate(value, raw)
                if eax.startswith('(int)"'):
                    raise Unsupported("string returned as a value")
                continue
            if text == "xor eax, eax":
                eax = "0"
                continue
            found = re.fullmatch(r"mov (dword|word|byte) ptr \[(0x[0-9a-f]+)\], (0x[0-9a-f]+|\d+)", text)
            if found and not (found[1] == "dword" and self.relocated(address + len(raw) - 4, raw[-4:])):
                self.flush_call(last_call)
                last_call = None
                self.statements.append("%s = %s;" % (self.global_name(int(found[2], 16), SIZES[found[1]]), int(found[3], 0)))
                continue
            found = re.fullmatch(r"mov dword ptr \[(0x[0-9a-f]+)\], eax", text)
            if found and eax is not None:
                target = self.global_name(int(found[1], 16), "int")
                if eax == "<call>":
                    self.statements.append("%s = %s;" % (target, last_call))
                    last_call = None
                else:
                    self.flush_call(last_call)
                    last_call = None
                    self.statements.append("%s = %s;" % (target, eax))
                eax = None
                continue
            found = re.fullmatch(r"call (0x[0-9a-f]+)", text)
            if found:
                self.flush_call(last_call)
                target = int(found[1], 16)
                count = 0
                if index < len(body) and re.fullmatch(r"add esp, (0x[0-9a-f]+|\d+)", body[index][2]):
                    count = int(body[index][2].split(", ")[1], 0) // 4
                    index += 1
                if count != len(pending):
                    raise Unsupported("argument count does not match stack cleanup")
                if target in self.oracle.thunk_names:
                    name = self.oracle.thunk_names[target]
                    self.runtime.add(name)
                elif target in self.session.inventory:
                    name = "FUN_%08x" % target
                    self.functions.add(target)
                else:
                    raise Unsupported("call to an unknown target")
                last_call = "%s(%s)" % (name, ", ".join(reversed(pending)))
                pending, eax = [], "<call>"
                continue
            found = re.fullmatch(r"call dword ptr \[(0x[0-9a-f]+)\]", text)
            if found and int(found[1], 16) in self.oracle.import_names:
                self.flush_call(last_call)
                name = self.oracle.import_names[int(found[1], 16)]
                if self.imports.setdefault(name, len(pending)) != len(pending):
                    raise Unsupported("import called with two argument counts")
                last_call = "%s(%s)" % (name, ", ".join("(int)" + a if a.startswith(("&", '"', "FUN_")) else a for a in reversed(pending)))
                pending, eax = [], "<call>"
                continue
            if text == "jmp 0x%x" % exit_address and index == len(body) and eax is not None:
                if eax == "<call>":
                    self.statements.append("return %s;" % last_call)
                    last_call = None
                else:
                    self.flush_call(last_call)
                    last_call = None
                    self.statements.append("return %s;" % eax)
                eax = None
                continue
            raise Unsupported("instruction not handled: %s" % text)
        if pending or eax not in (None, "<call>"):
            raise Unsupported("values left over at the end")
        self.flush_call(last_call)
        return self.source()

    def flush_call(self, call):
        if call:
            self.statements.append(call + ";")

    def source(self):
        returns = any(line.startswith("return") for line in self.statements)
        lines = ["// MATCH: todo", "// Oracle function at virtual address 0x%08x. Written by tools/match_auto.py." % self.va, ""]
        lines += ["extern %s DAT_%08x;" % (kind, value) for value, kind in sorted(self.globals.items())]
        lines += ["int FUN_%08x();" % value for value in sorted(self.functions) if value != self.va]
        lines += ["int %s();" % name for name in sorted(self.runtime)]
        lines += ["__declspec(dllimport) int __stdcall %s(%s);" % (name, ", ".join(["int"] * count) or "void") for name, count in sorted(self.imports.items())]
        parameters = ", ".join("int a%d" % (i + 1) for i in range(self.parameters))
        lines += ["", "%s FUN_%08x(%s)" % ("int" if returns else "void", self.va, parameters), "{"]
        lines += ["    " + line for line in self.statements] + ["}", ""]
        return "\n".join(lines)


def immediate(value, raw):
    """A pushed constant: the short form sign-extends one byte, the long form is used otherwise."""
    if len(raw) == 2 and value >= 0x80:
        value -= 0x100
    elif value >= 0x80000000:
        value -= 0x100000000
    return str(value) if -10 < value < 10 else ("-0x%x" % -value if value < 0 else "0x%x" % value)


def main(argv=None):
    arguments = sys.argv[1:] if argv is None else argv
    session = match.Session()
    done = {match.symbol_va(name) for path in match.source_files()
            for name in re.findall(r"\b(\w+_[0-9a-fA-F]{8})\s*\(\s*[^;]*\)\s*\{", path.read_text(encoding="utf-8", errors="replace"))}
    targets = [match.parse_va(text) for text in arguments] or [va for va in session.game_functions() if va not in done]
    written = {}
    match.SRC.mkdir(parents=True, exist_ok=True)
    for va in targets:
        path = match.SRC / ("fn_%08x.c" % va)
        if path.exists():
            continue
        try:
            path.write_text(Lifter(session, va).lift(), encoding="utf-8")
            written[path] = va
        except Unsupported as reason:
            if arguments:
                print("0x%08x skipped: %s" % (va, reason))
    kind, description, report = session.evaluate_sources(sorted(written))
    kept = 0
    for path, va in written.items():
        entry = report[path]
        exact = kind == "original" and not entry["error"] and len(entry["functions"]) == 1 and entry["functions"][0]["exact"]
        if exact:
            match.stamp(path, "exact")
            kept += 1
        else:
            if arguments:
                print("0x%08x proposal rejected: %s" % (va, entry["error"] or "; ".join(entry["functions"][0]["problems"] + entry["functions"][0]["diff"][:12])))
            path.unlink()
    print("proposed %d, kept %d exact (compiler: %s)" % (len(written), kept, description))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
