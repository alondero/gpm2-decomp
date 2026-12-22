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
])
def test_known_functions_decompile_exactly(session, stdcall, va, why):
    _, results, failures = match_decomp.attempt([va], "test", 12)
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
