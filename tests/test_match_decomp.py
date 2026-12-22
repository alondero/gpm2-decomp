"""Tests for tools/match_decomp.py, the decompiler for unoptimised Visual C++ 2.0 code."""
import concurrent.futures
import re
from pathlib import Path

import pytest

from tools import match, match_decomp

ORACLE = Path(__file__).resolve().parents[1] / "GPM2" / "GPM2.EXE"
needs_oracle = pytest.mark.skipif(not ORACLE.is_file(), reason="oracle executable not present")
needs_compiler = pytest.mark.skipif(
    not any((match.ROOT / entry / "BIN" / "CL.EXE").is_file() for entry in match.load_config()["original"]["search"]),
    reason="Visual C++ 2.0 not present")


@pytest.fixture(scope="module")
def session():
    return match.Session()


@pytest.fixture(scope="module")
def stdcall():
    return match_decomp.stdcall_arity()


@needs_compiler
def test_debug_builds_can_run_at_the_same_time():
    folder = match.OUT / "test-parallel-debug"
    folder.mkdir(parents=True, exist_ok=True)
    paths = []
    for index in range(8):
        path = folder / ("pd_%d.c" % index)
        # A fresh constant defeats the object cache, so every build really runs.
        path.write_text("int F_%08x(int a) { int b; b = a + %d; return b; }\n" % (0x401000 + index, id(folder) % 100000 + index))
        paths.append(path)

    def build(path):
        return match.compile_sources([path], extra_flags=["/Zi"], cache="obj-test-pd")[2][path]

    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        outcomes = list(pool.map(build, paths))
    assert [outcome for outcome in outcomes if isinstance(outcome, str)] == []


def load(name):
    return match_decomp.Node("load", match_decomp.Node("laddr", v=name))


def test_strength_reduced_multiply_folds_back_to_one_constant():
    x = load(-4)
    nine = match_decomp.binary("+", x, match_decomp.multiply(x, 8))
    assert match_decomp.scaled(match_decomp.binary("+", match_decomp.multiply(nine, 4), x)) == (x, 37)


def test_equal_loads_evaluated_separately_are_not_merged():
    assert match_decomp.binary("+", load(-4), load(-4)).op == "bin"


def test_offset_inside_a_scaled_index_is_factored_out():
    x = load(-4)
    shifted = match_decomp.binary("+", match_decomp.multiply(x, 5), match_decomp.const(-5))
    base, factor = match_decomp.scaled(match_decomp.multiply(shifted, 10))
    assert factor == 50 and base.a[0] is x and base.a[1].v == -1


def test_negating_a_condition_twice_gives_it_back():
    both = match_decomp.Node("logic", *(match_decomp.Node("cmp", load(-4), load(-8), v=op) for op in ("<", "==")), v="&&")
    once = match_decomp.negate(both)
    assert (once.v, once.a[0].v, once.a[1].v) == ("||", ">=", "!=")
    assert match_decomp.negate(once).v == "&&"


@needs_oracle
def test_control_flow_is_recovered_in_source_form(session, stdcall):
    source = match_decomp.decompile(session, 0x00526520, stdcall).source()
    assert "switch (DAT_00717610) {" in source
    assert "for (_f.local_10 = 1; _f.local_10 <= 3; _f.local_10++) {" in source
    assert "goto" not in source


@needs_oracle
@needs_compiler
@pytest.mark.parametrize("va, why", [
    (0x0044FD80, "single local; operand order in a loop condition"),
    (0x004B7400, "empty default case after a break"),
    (0x0046F600, "constant inside a scaled index"),
    (0x00458B00, "loop condition with a side effect"),
    (0x004B3280, "function returning char"),
    (0x00526B00, "short against int comparison order"),
    (0x004428F0, "operands swapped, which the masked score cannot see"),
    (0x00502670, "switch with nothing but a default"),
    (0x0051E7C0, "switch with a range of cases"),
    (0x0044DDC0, "array filled with zeros"),
    (0x004F4BD0, "test of the high byte of a word"),
    (0x00454A30, "smaller of two values, first one loaded first"),
    (0x005242B0, "array indexed from below its start"),
    (0x004D3660, "ternary inside a condition"),
    (0x0050B100, "short fill"),
    (0x0040BC70, "copy whose tail is a word"),
    (0x004F9BD0, "address inside an object"),
    (0x0046D0F0, "array subscripts loaded last index first"),
    (0x00505AC0, "case that only breaks, after another break"),
    (0x004DE6B0, "operand order that only the declaration order can give"),
    (0x00478E80, "return and then break, in a switch that ends the function"),
    (0x004092F0, "product of three parameters, two of them multiplied apart"),
])
def test_known_functions_decompile_exactly(session, stdcall, va, why):
    _, results, failures = match_decomp.attempt([va], "test", 100)
    assert failures == {} and results[va][0], (why, results)


@needs_oracle
def test_spelling_alternatives_leave_the_default_text_alone(session, stdcall):
    writer = match_decomp.decompile(session, 0x0045AA80, stdcall)
    first = writer.source()
    assert writer.alternatives and writer.source() == first
    line, nodes = next(iter(writer.alternatives.items()))
    writer.choices = {id(nodes[0][0]): 1}
    changed = [k for k, (a, b) in enumerate(zip(first.split("\n"), writer.source().split("\n")), 1) if a != b]
    assert changed == [line]
    assert len(re.findall("\n", first)) == len(re.findall("\n", writer.source()))


@needs_compiler
def test_bucket_predicts_stack_slots():
    """Names in rising bucket order get slots going away from ebp, whatever order they are declared in."""
    names = sorted(["local_4", "local_8_c", "local_40_p", "i", "count", "x1", "Total", "local_4b0_d"], key=match_decomp.bucket)
    assert len({match_decomp.bucket(name) for name in names}) == len(names)
    folder = match.OUT / "test-bucket"
    folder.mkdir(parents=True, exist_ok=True)
    path = folder / "bk.c"
    path.write_text("void F_00401000(void) { int %s; %s }\n" % (
        ", ".join(reversed(names)), " ".join("%s = %d;" % (name, 100 + k) for k, name in enumerate(names))))
    built = match.compile_sources([path], cache="obj-test-bk")[2][path]
    assert not isinstance(built, str), built
    symbol, section, start, end = next(iter(match.CoffObject(built.read_bytes()).functions()))
    text = [item[2] for item in match.disassemble(section["data"][start:end], 0)]
    slots = {int(line.split(", ")[1], 0) - 100: int(line.split("ebp - ")[1].split("]")[0], 0) for line in text if line.startswith("mov dword ptr [ebp - ")}
    assert [slots[k] for k in range(len(names))] == [4 * (k + 1) for k in range(len(names))]


@needs_oracle
def test_separate_locals_keep_their_slots_in_any_declaration_order(session, stdcall):
    writer = match_decomp.decompile(session, 0x004DE6B0, stdcall)
    assert writer.split()
    for order in (sorted(writer.items), sorted(writer.items, reverse=True)):
        assert writer.arrange(order)
        shallow_first = sorted(order, reverse=True)
        keys = [(match_decomp.bucket(writer.names[offset]), -order.index(offset)) for offset in shallow_first]
        assert keys == sorted(keys)


@needs_oracle
def test_spelling_choices_stay_attached_to_the_same_expression(session, stdcall):
    """Choices are kept per expression, so drawing the text twice must offer the very same expressions."""
    writer = match_decomp.decompile(session, 0x0047BBC0, stdcall)
    writer.source()
    subscripts = [(node, count) for nodes in writer.alternatives.values() for node, count in nodes if node.op == "key"]
    assert subscripts
    for node, count in subscripts:
        for choice in range(1, count):
            writer.choices = {id(node): choice}
            writer.source()
            first = [item[0] for nodes in writer.alternatives.values() for item in nodes]
            writer.source()
            second = [item[0] for nodes in writer.alternatives.values() for item in nodes]
            assert len(first) == len(second) and all(a is b for a, b in zip(first, second))


@needs_oracle
@needs_compiler
def test_a_failing_search_keeps_the_plain_result(monkeypatch):
    def broken(*_):
        raise IndexError("search went wrong")

    monkeypatch.setattr(match_decomp, "refine", broken)
    sources, results, failures = match_decomp.attempt([0x004A7600], "test", 60)
    assert failures == {} and 0x004A7600 in sources
    assert "search went wrong" in results[0x004A7600][2]
