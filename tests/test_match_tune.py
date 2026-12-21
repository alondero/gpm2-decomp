"""Tests for compiler-shape rewrites used to tune Ghidra starters."""

from tools import match_tune
from tools.match_tune import merge_loop_initialisers


def test_merge_loop_initialisers_moves_a_preloop_store_into_the_for_header():
    source = """int FUN_0041a8f0(void)

{
  int local_c;
  int local_8;
  
  local_8 = 0;
  for (local_c = 0; local_c < 0x4e; local_c = local_c + 1) {
    local_8 = local_8 + 1;
  }
  return local_8;
}
"""
    variants = merge_loop_initialisers(source)
    assert "loop-then-preloop" in variants
    assert "  for (local_c = 0, local_8 = 0; local_c < 0x4e; local_c = local_c + 1) {" in variants["loop-then-preloop"]
    assert "  local_8 = 0;\n  for" not in variants["loop-then-preloop"]


def test_signed_local_scalars_rewrites_width_only_local_declarations_to_int():
    from tools.match_tune import signed_local_scalars

    source = """void FUN_00487020(void)
{
  undefined4 local_8;
  uint local_c;
  unsigned int local_10;
  
  for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
  }
}
"""
    variants = signed_local_scalars(source)
    assert "signed-locals" in variants
    assert "  int local_8;" in variants["signed-locals"]
    assert "  int local_c;" in variants["signed-locals"]
    assert "  unsigned int local_10;" in variants["signed-locals"]


def test_negative_range_comparisons_use_zero_boundary_form():
    from tools.match_tune import negative_range_comparisons

    source = "void f(int x)\n{\n  if (x <= -1) {\n    g();\n  }\n  if (x > -1) {\n    h();\n  }\n}\n"
    variants = negative_range_comparisons(source)
    assert "negative-range" in variants
    assert "if (x < 0)" in variants["negative-range"]
    assert "if (x >= 0)" in variants["negative-range"]


def test_final_switch_break_adds_the_missing_terminal_case_break_only():
    from tools.match_tune import final_switch_break

    source = """void f(int x)
{
  switch(x) {
  case 4:
    g();
    break;
  case 5:
    h();
  }
}
"""
    variants = final_switch_break(source)
    assert "final-switch-break" in variants
    assert variants["final-switch-break"].endswith("    h();\n    break;\n  }\n}\n")

    already = source.replace("    h();\n", "    h();\n    break;\n")
    assert final_switch_break(already) == {}


def test_merge_exclusive_branch_temporaries_reuses_signed_slots_across_if_else():
    from tools.match_tune import merge_exclusive_branch_temporaries

    source = """int f(int a,int b)
{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int local_8;

  if (a == 0) {
    uVar1 = (uint)(byte)DAT_x[b];
    uVar2 = (uint)(byte)DAT_x[a];
    if (uVar2 <= uVar1) {
      local_8 = uVar1 - uVar2;
    }
  }
  else {
    iVar3 = FUN_x(b);
    iVar4 = FUN_x(a);
    if (iVar4 <= iVar3) {
      local_8 = iVar3 - iVar4;
    }
  }
  return local_8;
}
"""
    variants = merge_exclusive_branch_temporaries(source)
    assert "merge-branch-temps-all" in variants
    merged = variants["merge-branch-temps-all"]
    assert "uint uVar1" not in merged
    assert "uint uVar2" not in merged
    assert "iVar3 = (uint)(byte)DAT_x[b];" in merged
    assert "iVar4 = (uint)(byte)DAT_x[a];" in merged
    assert "iVar4 <= iVar3" in merged


def test_copy_propagated_global_reload_rewrites_uses_after_assignment():
    from tools.match_tune import copy_propagated_global_reloads

    source = """void f(void)
{
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_general_edy_00717aa8,DAT_006e8ed0,0x14a0);
  FUN_x(DAT_006e8ed0);
}
"""
    variants = copy_propagated_global_reloads(source)
    assert "copy-prop-0-first" in variants
    first = variants["copy-prop-0-first"]
    assert "s_general_edy_00717aa8,DAT_006dc704,0x14a0" in first
    assert "FUN_x(DAT_006e8ed0)" in first
    assert "copy-prop-0-all" in variants
    assert "FUN_x(DAT_006dc704)" in variants["copy-prop-0-all"]


def test_indexed_comparison_zero_variants_tune_which_memory_operand_loads_first():
    from tools.match_tune import indexed_comparison_zeroes

    source = "  if ((&DAT_0069eb35)[param_1 * 0xe78] != (&DAT_0069eb39)[param_1 * 0xe78]) {\n"
    variants = indexed_comparison_zeroes(source)
    assert "indexed-left-zero" in variants
    assert "[0 + param_1 * 0xe78] != (&DAT_0069eb39)" in variants["indexed-left-zero"]
    assert "indexed-right-zero" in variants
    assert "!= (&DAT_0069eb39)[0 + param_1 * 0xe78]" in variants["indexed-right-zero"]


def test_arithmetic_shape_rewrites_preserve_values_but_tune_constant_distribution():
    from tools.match_tune import arithmetic_shapes

    source = """void f(void)
{
  strcpy(&DAT_006dd500 + (DAT_00715088 * 5 + -5) * 10,param_7);
  FUN(param_1 * 0x10 + 0x20 + DAT_006be744);
}
"""
    variants = arithmetic_shapes(source)
    assert "stride-50" in variants
    assert "(DAT_00715088 - 1) * 50" in variants["stride-50"]
    assert "constant-before-memory" in variants
    assert "param_1 * 0x10 - -0x20 + DAT_006be744" in variants["constant-before-memory"]


def test_shape_variants_composes_the_rewrite_rules():
    from tools.match_tune import shape_variants

    source = """void f(void)
{
  undefined4 local_8;
  int local_c;
  
  local_8 = 0;
  for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
  }
}
"""
    variants = shape_variants(source)
    assert "signed-locals" in variants
    assert "loop-then-preloop" in variants


def test_extern_sign_flips_offer_one_mixed_width_global_variant_at_a_time():
    from tools.match_tune import extern_sign_flips

    source = """extern short DAT_00645d02;
extern unsigned short DAT_006b4754;
extern unsigned char DAT_0069c8b8;
extern char s_name_00717aa8[];

void FUN(void)
{
  DAT_00645d02 = 1;
  DAT_006b4754 = 2;
  DAT_0069c8b8 = 3;
}
"""
    variants = extern_sign_flips(source)
    assert "extern-sign-0" in variants
    assert "extern unsigned short DAT_00645d02;" in variants["extern-sign-0"]
    assert "extern-sign-1" in variants
    assert "extern short DAT_006b4754;" in variants["extern-sign-1"]
    assert "extern-sign-2" in variants
    assert "extern char DAT_0069c8b8;" in variants["extern-sign-2"]
    assert not any("s_name_00717aa8" in key for key in variants)


def test_negative_range_comparisons_rewrite_ghidra_lower_bound_ordering():
    from tools.match_tune import negative_range_comparisons

    assert "if (param_1 >= 0)" in negative_range_comparisons("if (-1 < param_1)") ["negative-range"]
    assert "if (DAT_0071b33c >= 0)" in negative_range_comparisons("if (-1 < DAT_0071b33c)") ["negative-range"]


def test_final_switch_break_supports_nested_switch_indentation():
    from tools.match_tune import final_switch_break

    source = """void FUN(void)
{
  int local_8;

  for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
    switch(param_1) {
    case 4:
      local_8 = 1;
      break;
    case 5:
      local_8 = 2;
    }
  }
}
"""
    assert "local_8 = 2;\n      break;" in final_switch_break(source)["final-switch-break"]


def test_extern_sign_flips_skip_address_only_byte_externs():
    from tools.match_tune import extern_sign_flips

    source = "extern unsigned char DAT_0053e018;\n\nvoid FUN(void)\n{\n  *(int *)(&DAT_0053e018 + 4) = 0;\n}\n"
    assert extern_sign_flips(source) == {}


def test_shape_variants_include_value_used_extern_sign_flips():
    from tools.match_tune import shape_variants

    source = "extern short DAT_00645d02;\n\nvoid FUN(void)\n{\n  DAT_00645d02 = 1;\n}\n"
    assert "extern-sign-0" in shape_variants(source)


def test_oracle_variants_declare_stdcall_cleanup_parameters():
    from tools.match_tune import oracle_shape_variants

    source = "void FUN_004d6e60(void)\n\n{\n  FUN_00401230();\n}\n"
    variants = oracle_shape_variants(source, [(0, "", "ret 0x10")])
    assert "stdcall-cleanup" in variants
    assert "void __stdcall FUN_004d6e60(int param_1,int param_2,int param_3,int param_4)" in variants["stdcall-cleanup"]


def test_oracle_variants_pad_missing_frame_allocation():
    from tools.match_tune import oracle_shape_variants

    source = "void FUN_004b81e0(void)\n\n{\n  Sleep(3);\n}\n"
    variants = oracle_shape_variants(source, [(0, "", "sub esp, 0xc8"), (0, "", "ret")], generated_alloc=0)
    assert "oracle-frame-pad" in variants
    assert "undefined1 local_pad[200];" in variants["oracle-frame-pad"]


def test_oracle_variants_do_not_pad_when_generated_frame_matches():
    from tools.match_tune import oracle_shape_variants

    source = "void FUN_004b81e0(void)\n\n{\n  Sleep(3);\n}\n"
    instructions = [(0, "", "sub esp, 0xc8"), (0, "", "ret")]
    assert "oracle-frame-pad" not in oracle_shape_variants(source, instructions, generated_alloc=200)


def test_frame_allocation_reads_vc2_prologue_forms():
    from tools.match_tune import frame_allocation

    assert frame_allocation(bytes.fromhex("558bec81ecc8000000")) == 200
    assert frame_allocation(bytes.fromhex("558bec83ec08")) == 8
    assert frame_allocation(bytes.fromhex("558bec535657")) == 0


def test_oracle_loadstring_address_temps_interleave_copies_after_each_load():
    from tools.match_tune import oracle_loadstring_address_temps

    source = """void FUN_0040d500(void)
{
  undefined1 local_pad[8];
  char local_d0 [200];

  LoadStringA(DAT_006f7348,0x2522,&DAT_006dace0,0xff);
  sprintf(local_d0,&DAT_00715928,&DAT_006dace0);
  LoadStringA(DAT_006f7348,0x2523,&DAT_006dace0,0xff);
  sprintf(local_d0,&DAT_00715930,&DAT_006dace0);
}
"""
    instructions = [
        (0, b"", "call dword ptr [0x7208a0]"),
        (1, b"", "mov dword ptr [ebp - 0xd0], 0x6dace0"),
        (2, b"", "call dword ptr [0x7208a0]"),
        (3, b"", "mov dword ptr [ebp - 0xd4], 0x6dace0"),
    ]
    variants = oracle_loadstring_address_temps(source, instructions)
    assert variants
    assert any(
        "LoadStringA(DAT_006f7348,0x2522,&DAT_006dace0,0xff);\n  ff = (int)&DAT_006dace0;\n  sprintf(local_d0,&DAT_00715928,ff);" in variant
        and "LoadStringA(DAT_006f7348,0x2523,&DAT_006dace0,0xff);\n  ss = (int)&DAT_006dace0;\n  sprintf(local_d0,&DAT_00715930,ss);" in variant
        and "local_pad" not in variant
        for variant in variants.values()
    )

    from tools.match_tune import oracle_shape_variants

    assert any(key.startswith("loadstring-address-temps-") for key in oracle_shape_variants(source, instructions))

    assert oracle_loadstring_address_temps(variants["loadstring-address-temps-late"], instructions) == {}


def test_nonzero_byte_tests_offer_positive_boundary_form():
    from tools.match_tune import nonzero_byte_tests

    variants = nonzero_byte_tests(r"if (DAT_006adb1e != '\0') {")
    assert "nonzero-byte-positive" in variants
    assert "DAT_006adb1e > 0" in variants["nonzero-byte-positive"]


def test_duplicate_loop_initialiser_reinserts_a_deduplicated_store():
    from tools.match_tune import duplicate_loop_initialiser

    source = "  for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {\n"
    variants = duplicate_loop_initialiser(source)
    assert "duplicate-loop-init" in variants
    assert variants["duplicate-loop-init"].startswith("  local_8 = 0;\n  for (local_8 = 0;")


def test_scalar_comparison_zeroes_tune_local_operand_order():
    from tools.match_tune import scalar_comparison_zeroes

    variants = scalar_comparison_zeroes("  if (local_c != local_8) {\n")
    assert "scalar-left-zero" in variants
    assert "(local_c + 0) != local_8" in variants["scalar-left-zero"]
    assert "scalar-right-zero" in variants
    assert "local_c != (local_8 + 0)" in variants["scalar-right-zero"]


def test_signed_locals_and_unsigned_externs_offer_a_combined_variant():
    from tools.match_tune import signed_locals_and_externs

    source = """extern unsigned int DAT_00715088;

void FUN(void)
{
  undefined4 local_8;

  for (local_8 = 2; local_8 < DAT_00715088; local_8 = local_8 + 1) {
  }
}
"""
    variant = signed_locals_and_externs(source)["signed-locals-externs"]
    assert "extern int DAT_00715088;" in variant
    assert "int local_8;" in variant


def test_inclusive_integer_boundaries_offer_strict_constant_form():
    from tools.match_tune import integer_boundary_comparisons

    variants = integer_boundary_comparisons("  if (local_8 <= 0xf) {\n")
    assert "integer-boundary" in variants
    assert "local_8 < 0x10" in variants["integer-boundary"]


def test_oracle_stdcall_rewrites_the_definition_not_a_prototype():
    from tools.match_tune import oracle_shape_variants

    source = "int FUN_004d6340(void);\n\nvoid FUN_004d6e60(void)\n\n{\n  FUN_004d6340();\n}\n"
    variant = oracle_shape_variants(source, [(0, "", "ret 0x10")])["stdcall-cleanup"]
    assert "int FUN_004d6340(void);" in variant
    assert "void __stdcall FUN_004d6e60(" in variant


def test_nonzero_numeric_tests_offer_positive_form():
    from tools.match_tune import nonzero_numeric_tests

    variants = nonzero_numeric_tests("if (*(int *)(&DAT_0069f4ec + x) == 0) {\nif (DAT_0069c998 != 0) {\n")
    assert "nonzero-numeric-positive" in variants
    assert "DAT_0069c998 > 0" in variants["nonzero-numeric-positive"]


def test_inline_single_use_call_result_removes_ghidra_temporary():
    from tools.match_tune import inline_single_use_call_results

    source = """void FUN_00489940(int param_1)
{
  undefined1 uVar1;

  uVar1 = FUN_00489a20(param_1);
  *(undefined1 *)(param_1 * 0x606 + DAT_00638ba8) = uVar1;
}
"""
    variant = inline_single_use_call_results(source)["inline-call-result-0"]
    assert "uVar1" not in variant
    assert "*(undefined1 *)(param_1 * 0x606 + DAT_00638ba8) = FUN_00489a20(param_1);" in variant


def test_direct_return_variants_turn_terminal_constant_assignments_into_returns():
    from tools.match_tune import direct_return_constants

    source = """int FUN_004a0930(int param_1)
{
  int iVar1;

  if (param_1 == -1) {
    iVar1 = 100;
  }
  else {
    iVar1 = 2;
  }
  return iVar1;
}
"""
    variants = direct_return_constants(source)
    assert "direct-return-constant-0" in variants
    assert "    return 100;" in variants["direct-return-constant-0"]
    assert "iVar1 = 100;" not in variants["direct-return-constant-0"]


def test_direct_return_variants_include_returned_parameter_assignments():
    from tools.match_tune import direct_return_constants

    source = """int FUN_004f86d0(unsigned int param_1)
{
  if (param_1 == -1) {
    param_1 = -1;
  }
  return param_1;
}
"""
    variants = direct_return_constants(source)
    assert any("    return -1;" in variant for variant in variants.values())


def test_negated_comparison_masks_offer_the_equivalent_ternary():
    from tools.match_tune import comparison_mask_ternaries

    variants = comparison_mask_ternaries("  FUN_0044eb90(4,-(param_1 == 0) & 4);\n")
    assert any("-(param_1 == 0) & 4" not in variant for variant in variants.values())
    assert any("(param_1 == 0 ? 4 : 0)" in variant for variant in variants.values())

    variants = comparison_mask_ternaries("  x = (-(uint)(value == 5) & 0x23) + 0x172;\n")
    assert any("(value == 5 ? 0x23 : 0)" in variant for variant in variants.values())


def test_single_use_constant_locals_offer_volatile_storage():
    from tools.match_tune import volatile_single_use_locals

    source = """void FUN_00401000(void)
{
  unsigned int iVar1;
  int local_8;

  iVar1 = (int)&DAT_006dace0;
  FUN_00402000(0,iVar1,2);
  for (local_8 = 0; local_8 < 2; local_8 = local_8 + 1) {
  }
}
"""
    variants = volatile_single_use_locals(source)
    assert any("volatile unsigned int iVar1;" in variant for variant in variants.values())
    assert all("volatile int local_8;" not in variant for variant in variants.values())


def test_byte_parameters_offer_stack_width_widening():
    from tools.match_tune import parameter_width_widening

    source = "void FUN_00401000(char param_1,byte param_2,int param_3)\n{\n}\n"
    variants = parameter_width_widening(source)
    assert any("void FUN_00401000(int param_1,byte param_2,int param_3)" in variant for variant in variants.values())
    assert any("void FUN_00401000(char param_1,int param_2,int param_3)" in variant for variant in variants.values())


def test_empty_else_blocks_are_removed():
    from tools.match_tune import remove_empty_else_blocks

    source = """  if (value == 0) {
    call();
  }
  else {
  }
  next();
"""
    variants = remove_empty_else_blocks(source)
    assert variants
    assert "  else {\n  }\n" not in variants["remove-empty-else-0"]
    assert "  if (value == 0) {\n    call();\n  }\n  next();\n" == variants["remove-empty-else-0"]


def test_reused_constant_address_locals_offer_a_second_spill_slot():
    from tools.match_tune import split_constant_address_locals

    source = """void FUN_00401000(void)
{
  int iVar1;

  undefined1 local_pad[4];

  iVar1 = (int)&DAT_006dace0;
  FUN_00402000(3,iVar1);
  FUN_00402000(3,&DAT_006dace0);
}
"""
    variants = split_constant_address_locals(source)
    assert variants
    changed = variants["split-address-local-0"]
    assert "int iVar2;" in changed
    assert "iVar2 = (int)&DAT_006dace0;" in changed
    assert "FUN_00402000(3,iVar2);" in changed
    assert "local_pad" not in changed


def test_tune_overwrites_an_existing_partial_source_with_a_proven_exact(tmp_path, monkeypatch):
    import tools.match_tune as tune_tool
    from tools import match

    va = 0x00401000
    starters = tmp_path / "starters"
    src = tmp_path / "src"
    starters.mkdir()
    src.mkdir()
    source = """// MATCH: todo
int FUN_00401000(int param_1)
{
  if (param_1 == -1) {
    param_1 = -1;
  }
  return param_1;
}
"""
    starter = starters / "fn_00401000.c"
    starter.write_text(source)
    (starters / "index.json").write_text('{"00401000": {"score": 0.9}}')
    destination = src / "fn_00401000.c"
    destination.write_text(source)
    monkeypatch.setattr(match, "STARTERS", starters)
    monkeypatch.setattr(match, "SRC", src)
    monkeypatch.setattr(match, "oracle_extent", lambda *args: b"")
    monkeypatch.setattr(match, "disassemble", lambda *args: [])

    def exact_evaluator(session, candidates, jobs=1, batch_size=200):
        return {
            path: ((0.9, 0.9, False, None) if path == starter.resolve() else (1.0, 1.0, True, None))
            for path in candidates
        }

    monkeypatch.setattr(tune_tool, "evaluate_variant_batch", exact_evaluator)
    session = type("FakeSession", (), {"oracle": None, "inventory": None})()
    states, exact, _ = tune_tool.tune(session, [(va, 0.9)], rounds=1, write_exact=True)
    assert exact == [va]
    assert states[va]["source"] != source
    assert destination.read_text() != source
    assert destination.read_text().startswith("// MATCH: exact")


def test_evaluate_variant_batch_reports_raw_and_structural_scores(tmp_path):
    from tools.match_tune import evaluate_variant_batch

    class FakeSession:
        def evaluate_sources(self, paths):
            return "original", "fake", {
                path: {"error": None, "functions": [{"va": candidates[path], "score": 0.4, "shape_score": 0.95, "exact": False, "problems": []}]}
                for path in paths
            }

    candidate = tmp_path / "candidate.c"
    candidates = {candidate: 0x00401000}
    results = evaluate_variant_batch(FakeSession(), candidates)
    assert results[candidate] == (0.4, 0.95, False, None)


def test_tune_keeps_public_raw_scores_separate_from_greedy_structural_scores(tmp_path, monkeypatch):
    import tools.match_tune as tune_tool
    from tools import match

    va = 0x00401000
    starters = tmp_path / "starters"
    src = tmp_path / "src"
    starters.mkdir()
    src.mkdir()
    source = """// MATCH: todo
int FUN_00401000(int param_1)
{
  if (param_1 == -1) {
    param_1 = -1;
  }
  return param_1;
}
"""
    starter = starters / "fn_00401000.c"
    starter.write_text(source)
    index_path = starters / "index.json"
    index_path.write_text('{"00401000": {"score": 0.9}}')
    monkeypatch.setattr(match, "STARTERS", starters)
    monkeypatch.setattr(match, "SRC", src)
    monkeypatch.setattr(match, "oracle_extent", lambda *args: b"")
    monkeypatch.setattr(match, "disassemble", lambda *args: [])

    def improving_evaluator(session, candidates, jobs=1, batch_size=200):
        results = {}
        for path in candidates:
            if path == starter.resolve():
                results[path] = (0.9, 0.9, False, None)
            else:
                results[path] = (0.5, 0.98, False, None)
        return results

    monkeypatch.setattr(tune_tool, "evaluate_variant_batch", improving_evaluator)
    session = type("FakeSession", (), {"oracle": None, "inventory": None})()
    states, exact, improved = tune_tool.tune(session, [(va, 0.9)], rounds=1, write_exact=True)
    assert exact == []
    assert improved == 1
    assert states[va]["score"] == 0.5
    assert states[va]["shape_score"] == 0.98
    import json
    entry = json.loads(index_path.read_text())["00401000"]
    assert entry["score"] == 0.5
    assert entry["shape_score"] == 0.98


def test_evaluate_variant_batch_splits_large_batches_for_parallel_compiles(tmp_path):
    from tools.match_tune import evaluate_variant_batch

    calls = []

    class FakeSession:
        def evaluate_sources(self, paths):
            calls.append(list(paths))
            report = {}
            for path in paths:
                report[path] = {"error": None, "functions": [{"va": candidates[path], "score": 0.0, "exact": False, "problems": []}]}
            return "original", "fake", report

    candidates = {tmp_path / ("c%03d.c" % n): 0x401000 + n * 0x10 for n in range(205)}
    results = evaluate_variant_batch(FakeSession(), candidates, jobs=3, batch_size=80)
    assert len(results) == 205
    assert len(calls) == 3
    assert max(len(call) for call in calls) <= 80


def test_strict_integer_boundaries_offer_inclusive_constant_form():
    from tools.match_tune import strict_integer_boundaries

    variants = strict_integer_boundaries("  if (local_8 < 0x10) {\n")
    assert "integer-boundary-strict" in variants
    assert "local_8 <= 0xf" in variants["integer-boundary-strict"]


def test_invert_if_else_swaps_simple_equality_branches():
    from tools.match_tune import invert_if_else_branches

    source = """void FUN(void)
{
  if (DAT_0069f2a4 == '\0') {
    one();
  }
  else {
    two();
  }
}
"""
    variant = invert_if_else_branches(source)["invert-if-else-0"]
    assert "if (DAT_0069f2a4 != '\0')" in variant
    assert variant.index("two();") < variant.index("one();")


def test_parameter_sign_flips_offer_one_width_only_parameter_at_a_time():
    from tools.match_tune import parameter_sign_flips

    source = "void FUN_00401000(undefined4 param_1,int param_2)\n\n{\n  if (param_1 < 3) {\n  }\n}\n"
    variants = parameter_sign_flips(source)
    assert "param-sign-0" in variants
    assert "void FUN_00401000(int param_1,int param_2)" in variants["param-sign-0"]


def test_inverse_constant_propagation_matches_casted_zero_constants():
    from tools.match_tune import inverse_global_constant_propagation

    source = """void FUN(void)
{
  DAT_00638ba8 = 0;
  DAT_0066e53c = (void *)0x0;
}
"""
    variants = inverse_global_constant_propagation(source)
    assert variants
    assert "DAT_0066e53c = DAT_00638ba8;" in variants["inverse-constant-prop-0"]


def test_if_without_else_can_move_body_into_else_after_inversion():
    from tools.match_tune import invert_if_without_else

    source = """void FUN(void)
{
  if (DAT_0069f2a4 == '\0') {
    one();
  }
  after();
}
"""
    variant = invert_if_without_else(source)["invert-empty-if-0"]
    assert "if (DAT_0069f2a4 != '\0')" in variant
    assert variant.index("else") < variant.index("one();")


def test_flag_controlled_do_while_becomes_the_loop_condition():
    from tools.match_tune import flag_controlled_do_whiles

    source = """void FUN(void)
{
  int done;

  do {
    done = scan();
    if (done) {
      return;
    }
  } while( true );
}
"""
    variants = flag_controlled_do_whiles(source)
    assert "flag-do-while-0" in variants
    variant = variants["flag-do-while-0"]
    assert "  } while (done == 0);" in variant
    assert "if (done)" not in variant
    assert "return;" not in variant

    empty_guard = source.replace("      return;\n", "")
    empty_variant = flag_controlled_do_whiles(empty_guard)["flag-do-while-0"]
    assert "  } while (done == 0);" in empty_variant
    assert flag_controlled_do_whiles in match_tune.RULES


def test_conjunction_guard_can_be_split_into_early_returns():
    from tools.match_tune import split_conjunction_guards

    source = """int FUN(int param_1,int param_2)
{
  if (((byte)(&DAT_0069eb58)[param_1] != param_2) && (DAT_0069eb24 != 0)) {
    scan();
  }
  return 1;
}
"""
    variants = split_conjunction_guards(source)
    assert variants
    variant = variants["split-conjunction-guard-0"]
    assert "if ((byte)(&DAT_0069eb58)[param_1] == param_2)" in variant
    assert "if (DAT_0069eb24 == 0)" in variant
    assert variant.count("return 1;") == 3
    assert variant.index("scan();") > variant.index("if (DAT_0069eb24 == 0)")


def test_invert_condition_handles_relational_operators_without_overlap():
    from tools.match_tune import invert_condition

    assert invert_condition("local_8 <= 3") == "local_8 > 3"
    assert invert_condition("local_8 >= 3") == "local_8 < 3"


def test_oracle_variants_split_constants_using_consecutive_adds():
    from tools.match_tune import oracle_shape_variants

    source = "void FUN_00430bb0(void)\n\n{\n  sprintf(param_1 * 0x1b0 + 0x6b47ea);\n}\n"
    instructions = [(0, "", "add eax, 0x6b4780"), (1, "", "add eax, 0x6a"), (2, "", "ret")]
    variant = oracle_shape_variants(source, instructions)["oracle-split-add-0"]
    assert "0x6b4780 + 0x6a" in variant
    assert "0x6b47ea" not in variant


def test_oracle_variants_move_split_offsets_outside_pointer_casts():
    from tools.match_tune import oracle_shape_variants

    source = "void FUN_00430bb0(void)\n\n{\n  sprintf((char *)(param_1 * 0x1b0 + 0x6b47ea),x);\n}\n"
    instructions = [(0, "", "add eax, 0x6b4780"), (1, "", "add eax, 0x6a"), (2, "", "ret")]
    variants = oracle_shape_variants(source, instructions)
    variant = variants["oracle-pointer-split-add-0"]
    assert "(char *)(param_1 * 0x1b0 + 0x6b4780) + 0x6a" in variant


def test_split_return_expression_reintroduces_result_temporary_and_removes_padding():
    from tools.match_tune import split_return_expressions

    source = """int FUN_004a76f0(int param_1)
{
  undefined1 local_pad[4];

  int local_8;

  local_8 = 2;
  return local_8 * 1000 + param_1;
}
"""
    variant = split_return_expressions(source)["split-return-0"]
    assert "undefined1 local_pad" not in variant
    assert "int iVar1;" in variant
    assert "iVar1 = local_8 * 1000 + param_1;\n  return iVar1;" in variant


def test_inverse_global_constant_propagation_reuses_prior_global_assignment():
    from tools.match_tune import inverse_global_constant_propagation

    source = "void FUN(void)\n{\n  DAT_006be744 = 0;\n  DAT_006e8eec = 0;\n}\n"
    variant = inverse_global_constant_propagation(source)["inverse-constant-prop-0"]
    assert "DAT_006e8eec = DAT_006be744;" in variant


def test_hoist_loop_initialiser_moves_preloop_store_to_function_start():
    from tools.match_tune import hoist_loop_initialisers

    source = """void FUN(void)
{
  int local_8;

  DAT_0069c8fc = 0;
  local_8 = 0;
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
  }
}
"""
    variant = hoist_loop_initialisers(source)["hoist-loop-init-0"]
    assert variant.index("local_8 = 0;") < variant.index("DAT_0069c8fc")
    assert variant.count("local_8 = 0;") == 2


def test_integer_boundary_variants_target_one_comparison_at_a_time_and_array_operands():
    from tools.match_tune import integer_boundary_comparisons

    source = "  for (i = 0; i <= 0x20; i = i + 1) {\n  }\n  while (3 < local_1c[local_8]) {\n  }\n  for (i = 0; i <= 0xd; i = i + 1) {\n  }\n"
    variants = integer_boundary_comparisons(source)
    assert "i < 0x21" in variants["integer-boundary"]
    assert "i <= 0xd" in variants["integer-boundary"]
    assert any("local_1c[local_8] >= 4" in variant for variant in variants.values())


def test_zero_equality_offer_nonpositive_unsigned_form():
    from tools.match_tune import zero_equality_tests

    source = "if (*(int *)(&DAT_0069f4ec + DAT_0069c998 * 0xe78) == 0) {\n"
    variant = zero_equality_tests(source)["zero-equality-nonpositive"]
    assert "*(int *)(&DAT_0069f4ec + DAT_0069c998 * 0xe78) <= 0" in variant


def test_zero_nonpositive_can_widen_dword_casts_to_unsigned():
    from tools.match_tune import zero_equality_tests

    source = "if (*(int *)(&DAT_0069f4ec + x) == 0) {\n"
    variants = zero_equality_tests(source)
    assert "zero-equality-unsigned" in variants
    assert "*(unsigned int *)(&DAT_0069f4ec + x) <= 0" in variants["zero-equality-unsigned"]


def test_copy_chain_reversal_writes_the_second_global_first():
    from tools.match_tune import reverse_copy_chains

    source = "  DAT_006973d8 = value;\n  DAT_006973d9 = DAT_006973d8;\n"
    variant = reverse_copy_chains(source)["reverse-copy-chain-0"]
    assert "DAT_006973d9 = value;\n  DAT_006973d8 = DAT_006973d9;" in variant


def test_oracle_split_add_attaches_offset_to_a_multiplied_index():
    from tools.match_tune import oracle_shape_variants

    source = "void FUN_00430bb0(void)\n\n{\n  sprintf(param_1 * 0x1b0 + param_2 * 0x90 + 0x6b47ea);\n}\n"
    instructions = [(0, "", "add eax, 0x6b4780"), (1, "", "add eax, 0x6a"), (2, "", "ret")]
    variants = oracle_shape_variants(source, instructions)
    assert any("param_2 * 0x90 + 0x6a" in variant and "0x6b4780" in variant for variant in variants.values())


def test_cache_global_address_reintroduces_pointer_temporary_and_removes_padding():
    from tools.match_tune import cache_global_addresses

    source = """void FUN_0040eec0(void)
{
  undefined1 local_pad[4];

  LoadStringA(1,2,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,1,2,0);
}
"""
    variant = cache_global_addresses(source)["cache-global-address-1"]
    assert "undefined1 local_pad" not in variant
    assert "int iVar1;" in variant
    assert "iVar1 = (int)&DAT_006dace0;" in variant
    assert "FUN_004039a0(iVar1,1,2,0);" in variant


def test_merge_byte_locals_packs_adjacent_bytes_into_one_array():
    from tools.match_tune import merge_byte_locals

    source = """void FUN_004118c0(int param_1)
{
  undefined1 local_8;
  undefined1 local_7;

  local_8 = 1;
  local_7 = 2;
  FUN_00506c40(&local_8,2);
}
"""
    variant = merge_byte_locals(source)["merge-byte-locals-0"]
    assert "undefined1 local_4[2];" in variant
    assert "local_4[0] = 1;" in variant
    assert "local_4[1] = 2;" in variant
    assert "&local_4[0]" in variant


def test_else_if_after_return_can_be_flattened_to_independent_if():
    from tools.match_tune import flatten_else_after_return

    source = "  if (param_2 == -1) {\n    return 100;\n  }\n  else if (x < y) {\n"
    variant = flatten_else_after_return(source)["flatten-return-else-0"]
    assert "}\n  if (x < y)" in variant


def test_byte_casts_offer_unsigned_variant():
    from tools.match_tune import unsigned_byte_casts

    variants = unsigned_byte_casts("if ((char)DAT_007153fc != '\0') {\n")
    assert "(byte)DAT_007153fc" in variants["unsigned-byte-cast"]


def test_integer_boundary_handles_additive_expressions():
    from tools.match_tune import integer_boundary_comparisons

    variants = integer_boundary_comparisons("if (0x27f < local_8 + 0x13) {\n")
    assert "local_8 + 0x13 >= 0x280" in variants["integer-boundary"]


def test_else_if_without_else_can_be_inverted_into_empty_positive_branch():
    from tools.match_tune import invert_if_without_else

    source = "  else if (DAT_00645d02 != 7) {\n    DAT_0069c998 = 0;\n  }\n"
    variant = invert_if_without_else(source)["invert-empty-if-0"]
    assert "else if (DAT_00645d02 == 7) {" in variant
    assert "else {\n    DAT_0069c998 = 0;" in variant


def test_case_following_default_can_be_moved_before_default():
    from tools.match_tune import hoist_case_before_default

    source = "  default:\n    fallback();\n    break;\n  case 0x14:\n    specific();\n    break;\n  }\n"
    variant = hoist_case_before_default(source)["case-before-default-0"]
    assert variant.index("case 0x14") < variant.index("default:")
    assert "specific();\n    break;\n  default:" in variant


def test_cached_global_address_can_move_to_a_later_use():
    from tools.match_tune import move_cached_global_addresses

    source = """void FUN_004f9f40(void)
{
  int iVar1;

  iVar1 = (int)&DAT_006dace0;
  LoadStringA(x,y,iVar1,0xff);
  FUN_0044e240(0,&DAT_006dace0,0x113);
}
"""
    variant = move_cached_global_addresses(source)["move-cached-address-0-1"]
    assert "LoadStringA(x,y,&DAT_006dace0,0xff);" in variant
    assert "iVar1 = (int)&DAT_006dace0;\n  FUN_0044e240(0,iVar1,0x113);" in variant


def test_global_copy_direction_can_be_flipped_one_assignment_at_a_time():
    from tools.match_tune import flip_global_copy_direction

    source = "  DAT_006e8b04 = DAT_0069c994;\n  DAT_0069c994 = DAT_006e8b04;\n"
    variants = flip_global_copy_direction(source)
    assert variants["flip-copy-direction-0"].startswith("  DAT_0069c994 = DAT_006e8b04;")
    assert variants["flip-copy-direction-1"].splitlines()[1] == "  DAT_006e8b04 = DAT_0069c994;"


def test_empty_nonzero_guard_can_precede_zeroing_a_global():
    from tools.match_tune import empty_nonzero_guards

    source = "  DAT_0066d108 = 0;\n"
    variant = empty_nonzero_guards(source)["empty-nonzero-guard-0"]
    assert "if (DAT_0066d108 != 0) {\n  }\n  DAT_0066d108 = 0;" in variant


def test_adjacent_switch_cases_can_be_swapped():
    from tools.match_tune import swap_adjacent_case_blocks

    source = "  case 7:\n    seven();\n    break;\n  case 8:\n    eight();\n    break;\n  case 9:\n    nine();\n    break;\n"
    variant = swap_adjacent_case_blocks(source)["swap-cases-0"]
    assert variant.startswith("  case 8:\n    eight();")
    assert "break;\n  case 7:\n    seven();" in variant


def test_extern_sign_flips_treat_parenthesized_address_indexing_as_a_byte_value_use():
    from tools.match_tune import extern_sign_flips

    source = "extern char DAT_0069ec0e;\nvoid f(void)\n{\n  if ((&DAT_0069ec0e)[x] == '\0') {\n  }\n}\n"
    assert extern_sign_flips(source)


def test_global_in_additive_expression_can_be_zero_indexed():
    from tools.match_tune import zero_indexed_global_operands

    source = "  x = DAT_006e8eec + DAT_006f734c + -0x12;\n"
    variants = zero_indexed_global_operands(source)
    assert "(&DAT_006e8eec)[0] + DAT_006f734c" in variants["zero-index-global-0"]


def test_zeroed_global_write_can_be_restored_as_indexed_zero_initialisation():
    from tools.match_tune import index_zeroed_global_writes

    source = "  int local_c;\n  int local_8;\n  local_8 = 0;\n  local_c = 0;\n  _DAT_005ca150 = 0;\n"
    variants = index_zeroed_global_writes(source)
    assert any("*(int *)(&DAT_005ca150 + local_8 * 8) = local_c;" in variant for variant in variants.values())


def test_call_result_constant_adjustment_can_fold_into_assignment():
    from tools.match_tune import fold_call_result_adjustments

    source = """void f(void)
{
  int iVar1;

  iVar1 = FUN_004417d0(x,y);
  FUN_004087b0(iVar1 + -1);
}
"""
    variant = fold_call_result_adjustments(source)["fold-call-adjust-0"]
    assert "iVar1 = FUN_004417d0(x,y) + -1;" in variant
    assert "FUN_004087b0(iVar1);" in variant


def test_uninitialised_dead_result_return_can_be_removed():
    from tools.match_tune import remove_dead_result_returns

    source = """int f(void)
{
  undefined4 uVar1;

  if (x) {
    return 1;
  }
  else {
    return 0;
  }
  return uVar1;
}
"""
    variant = remove_dead_result_returns(source)["remove-dead-result-0"]
    assert "undefined4 uVar1" not in variant
    assert "return uVar1" not in variant


def test_local_type_widths_offer_signedness_and_integer_promotion_one_local_at_a_time():
    from tools.match_tune import local_type_widths

    source = """void FUN(void)
{
  char cVar1;
  short sVar2;
  int local_8;
  
  cVar1 = 1;
  sVar2 = 2;
}
"""
    variants = local_type_widths(source)
    assert any("  byte cVar1;" in variant for variant in variants.values())
    assert any("  int sVar2;" in variant for variant in variants.values())
    assert sum("byte cVar1" in variant for variant in variants.values()) == 1


def test_reorder_local_declarations_swaps_adjacent_frame_slots_and_moves_padding_late():
    from tools.match_tune import reorder_local_declarations

    source = """void FUN(void)
{
  HMENU hMenu;
  int local_c;
  undefined1 local_pad[4];
  
  local_c = 1;
}
"""
    variants = reorder_local_declarations(source)
    assert any("  int local_c;\n  HMENU hMenu;" in variant for variant in variants.values())
    assert any("  int local_c;\n  undefined1 local_pad[4];" in variant for variant in variants.values())


def test_byte_minus_one_literals_offer_unsigned_byte_boundary_spellings():
    from tools.match_tune import byte_minus_one_literals

    source = "  if ((&DAT_0069ee10)[local_8] != -1) {\n"
    variants = byte_minus_one_literals(source)
    assert "byte-minus-one-0" in variants
    assert "!= 0xff" in variants["byte-minus-one-0"]


def test_byte_increments_offer_direct_increment_and_unindexed_spellings():
    from tools.match_tune import byte_increments

    source = "  (&DAT_00718794)[0] = DAT_00718794 + '\\x01';\n"
    variants = byte_increments(source)
    assert any("DAT_00718794++;" in variant for variant in variants.values())
    assert any("DAT_00718794 = DAT_00718794 + 1;" in variant for variant in variants.values())


def test_byte_increments_offer_indexed_memory_postincrement():
    from tools.match_tune import byte_increments

    source = r"  (&DAT_0069ed1e)[param_2 * 0xe78] = (&DAT_0069ed1e)[param_2 * 0xe78] + '\x01';" + "\n"
    variants = byte_increments(source)
    assert any("(&DAT_0069ed1e)[param_2 * 0xe78]++;" in variant for variant in variants.values())


def test_additive_constant_splits_offer_reassociated_boundary_constants():
    from tools.match_tune import additive_constant_splits

    variants = additive_constant_splits("  y = param_1 * 2 - 0xf;\n")
    assert variants
    assert "param_1 * 2 - 0x10 + 1" in variants["split-add-constant-0"]


def test_short_cast_sign_flips_offer_one_cast_at_a_time():
    from tools.match_tune import short_cast_sign_flips

    source = "  x = (int)(short)DAT_006dc7e0 + (int)(unsigned short)DAT_006dc7e2;\n"
    variants = short_cast_sign_flips(source)
    assert any("(int)(unsigned short)DAT_006dc7e0" in variant for variant in variants.values())
    assert any("(int)(short)DAT_006dc7e2" in variant for variant in variants.values())


def test_multiplication_operand_swaps_offer_one_commuted_product_at_a_time():
    from tools.match_tune import multiplication_operand_swaps

    source = "  local_8 = (param_8 * param_3) / local_8;\n"
    variants = multiplication_operand_swaps(source)
    assert "swap-multiply-0" in variants
    assert "(param_3 * param_8)" in variants["swap-multiply-0"]


def test_assigned_global_uses_offer_copy_propagation_in_both_directions():
    from tools.match_tune import assigned_global_uses

    source = """void FUN(void)
{
  DAT_006803a0 = param_1;
  DAT_006803b0 = param_1 + 5;
  DAT_006803b4 = DAT_006803a0;
}
"""
    variants = assigned_global_uses(source)
    assert any("DAT_006803b0 = DAT_006803a0 + 5;" in variant for variant in variants.values())
    assert any("DAT_006803b4 = param_1;" in variant for variant in variants.values())


def test_zero_initialised_assignments_offer_additive_update_spellings():
    from tools.match_tune import zero_initialised_assignment_updates

    source = """  local_8 = 0;
  if (param_1 != param_2) {
    local_8 = 0x19;
  }
"""
    variants = zero_initialised_assignment_updates(source)
    assert any("local_8 = local_8 + 0x19;" in variant for variant in variants.values())
    assert any("local_8 += 0x19;" in variant for variant in variants.values())


def test_invert_condition_demorgan_inverts_parenthesised_or_comparisons():
    from tools.match_tune import invert_condition

    condition = "(DAT_0057b2ee == 0) || (DAT_0057b2e6 == 0)"
    assert invert_condition(condition) == "(DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)"
    condition = "(DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)"
    assert invert_condition(condition) == "(DAT_0057b2ee == 0) || (DAT_0057b2e6 == 0)"


def test_oracle_frame_padding_can_grow_shrink_and_move_after_declarations():
    from tools.match_tune import oracle_shape_variants

    source = """void FUN_00446130(void)

{
  undefined1 local_pad[4];
  int iVar1;
  
  iVar1 = 1;
}
"""
    grown = oracle_shape_variants(source, [(0, "", "sub esp, 0xc"), (0, "", "ret")], generated_alloc=8)
    assert "oracle-frame-pad-grow" in grown
    assert "undefined1 local_pad[8];" in grown["oracle-frame-pad-grow"]
    shrunk = oracle_shape_variants(source, [(0, "", "sub esp, 4"), (0, "", "ret")], generated_alloc=8)
    assert "oracle-frame-pad-shrink" in shrunk
    assert "local_pad" not in shrunk["oracle-frame-pad-shrink"]

    unpadded = source.replace("  undefined1 local_pad[4];\n", "")
    late = oracle_shape_variants(unpadded, [(0, "", "sub esp, 8"), (0, "", "ret")], generated_alloc=4)
    assert "oracle-frame-pad-late" in late
    assert "  int iVar1;\n  undefined1 local_pad[4];" in late["oracle-frame-pad-late"]


def test_comparison_operand_swaps_offer_commuted_and_reversed_spellings():
    from tools.match_tune import comparison_operand_swaps

    equality = comparison_operand_swaps("  if (DAT_006dc704 == local_8) {\n")
    assert any("if (local_8 == DAT_006dc704)" in variant for variant in equality.values())
    ordered = comparison_operand_swaps("  if (local_8 < param_1) {\n")
    assert any("if (param_1 > local_8)" in variant for variant in ordered.values())


def test_additive_operand_swaps_offer_one_commuted_sum_at_a_time():
    from tools.match_tune import additive_operand_swaps

    variants = additive_operand_swaps("  DAT_006803b0 = param_1 + DAT_006803a0;\n")
    assert "swap-add-0" in variants
    assert "DAT_006803a0 + param_1" in variants["swap-add-0"]


def test_inline_single_use_call_results_supports_library_calls():
    from tools.match_tune import inline_single_use_call_results

    source = """int f(void)
{
  int iVar1;
  
  iVar1 = strlen(param_1);
  if (iVar1 != 0) {
    g();
  }
}
"""
    variants = inline_single_use_call_results(source)
    assert variants
    assert any("if (strlen(param_1) != 0)" in variant for variant in variants.values())


def test_adjacent_assignment_swaps_reorder_independent_simple_copies():
    from tools.match_tune import adjacent_assignment_swaps

    source = """  uVar2 = DAT_006be734;
  uVar1 = DAT_006be730;
"""
    variants = adjacent_assignment_swaps(source)
    assert "swap-assignments-0" in variants
    assert variants["swap-assignments-0"].startswith("  uVar1 = DAT_006be730;\n  uVar2 = DAT_006be734;")


def test_cache_repeated_parameters_reuses_frame_padding_for_one_cached_use():
    from tools.match_tune import cache_repeated_parameters

    source = """void FUN_004f8630(int param_1,undefined4 param_2)

{
  undefined1 local_pad[4];
  HWND hWnd;
  
  FUN_x(param_2,param_1,param_2);
}
"""
    variants = cache_repeated_parameters(source)
    assert variants
    assert any("int local_cache;" in variant and "local_cache = param_2;" in variant for variant in variants.values())
    assert any("FUN_x(param_2,param_1,local_cache);" in variant for variant in variants.values())
    assert all("local_pad" not in variant for variant in variants.values())
    assert len(variants) <= 6


def test_prioritise_variants_uses_the_first_compiler_difference_shape():
    from tools.match_tune import prioritise_variants

    variants = {"swap-add-0": "a", "local-type-0": "b", "oracle-frame-pad": "c"}
    diff = ["- 00403513  sub esp, 4", "+ 00403513  sub esp, 8"]
    assert list(prioritise_variants(variants, diff))[:2] == ["oracle-frame-pad", "local-type-0"]

    variants = {"swap-add-0": "a", "invert-if-else-0": "b", "cache-global-address-0": "c"}
    diff = ["- 004a8f9f  je 0x4a8fce", "+ 004a8f9f  je 0x4a8fb2"]
    assert list(prioritise_variants(variants, diff))[0] == "invert-if-else-0"

    variants = {"swap-add-0": "a", "nested-guard-inverted-0": "b", "cache-global-address-0": "c"}
    assert list(prioritise_variants(variants, diff))[0] == "nested-guard-inverted-0"

    variants = {"swap-assignments-0": "a", "cache-global-address-0": "b", "local-type-0": "c"}
    diff = [
        "- 00465a01  mov dword ptr [ebp - 4], 0x6dace0",
        "- 00465a19  mov eax, dword ptr [ebp - 4]",
        "- 00465a1c  push eax",
        "+ 00465a12  push 0x6dace0",
    ]
    assert list(prioritise_variants(variants, diff))[0] == "cache-global-address-0"

    variants = {"local-type-0": "a", "zero-add-comparison-right-0": "b", "swap-comparison-0": "c"}
    diff = [
        "- 0045779c  cmp dword ptr [0x71760c], eax",
        "+ 0045779e  cmp dword ptr [ebp - 4], eax",
    ]
    assert list(prioritise_variants(variants, diff))[0] == "zero-add-comparison-right-0"

    variants = {"swap-add-0": "a", "loadstring-address-temps-late": "b", "local-type-0": "c"}
    assert list(prioritise_variants(variants, diff))[0] == "loadstring-address-temps-late"


    variants = {"local-type-0": "a", "zero-add-comparison-left-0": "b", "callee-width-0": "c", "extern-sign-5": "d"}
    diff = [
        "- 0045ee54  mov eax, dword ptr [0x69c994]",
        "- 0045ee59  cmp dword ptr [ebp + 8], eax",
        "+ 0045ee54  mov eax, dword ptr [ebp + 8]",
        "+ 0045ee57  cmp dword ptr [0x69c994], eax",
        "- 0045ee75  movsx eax, byte ptr [0x6dd4f8]",
        "+ 0045ee76  mov al, byte ptr [0x6dd4f8]",
    ]
    ordered = list(prioritise_variants(variants, diff))
    assert ordered[0] == "zero-add-comparison-left-0"
    assert ordered.index("extern-sign-5") < ordered.index("local-type-0")
    assert ordered.index("callee-width-0") < ordered.index("local-type-0")


def test_narrowing_cast_removals_offer_one_castless_expression_at_a_time():
    from tools.match_tune import narrowing_cast_removals

    variants = narrowing_cast_removals("  *(short *)ptr = -(short)abs(x);\n")
    assert "remove-narrow-cast-0" in variants
    assert "-abs(x)" in variants["remove-narrow-cast-0"]


def test_byte_pointer_casts_offer_zero_extending_pointee_spellings():
    from tools.match_tune import byte_pointer_casts

    variants = byte_pointer_casts("  if (*(char *)(ptr + 1) != *(char *)(ptr + 2)) {\n")
    assert "byte-pointer-cast-0" in variants
    assert "*(byte *)(ptr + 1)" in variants["byte-pointer-cast-0"]


def test_explicit_byte_value_casts_wrap_one_byte_global_comparison_at_a_time():
    from tools.match_tune import explicit_byte_value_casts

    source = "extern unsigned char DAT_0066dc37;\n\nvoid f(void)\n{\n  if (DAT_0066dc37 == '\x05') {\n  }\n}\n"
    variants = explicit_byte_value_casts(source)
    assert "explicit-byte-cast-0" in variants
    assert "if ((byte)DAT_0066dc37 ==" in variants["explicit-byte-cast-0"]


def test_zero_added_comparison_operands_offer_each_side_without_changing_meaning():
    from tools.match_tune import zero_added_comparison_operands

    source = "  for (local_8 = 5; local_8 < DAT_0071760c; local_8 = local_8 + 1) {\n  }\n"
    variants = zero_added_comparison_operands(source)
    assert "zero-add-comparison-right-0" in variants
    assert "local_8 < DAT_0071760c + 0" in variants["zero-add-comparison-right-0"]
    assert "zero-add-comparison-left-0" in variants
    assert "local_8 + 0 < DAT_0071760c" in variants["zero-add-comparison-left-0"]


def test_merge_adjacent_byte_arrays_preserves_the_second_array_offset():
    from tools.match_tune import merge_adjacent_byte_arrays

    source = "  undefined1 local_20 [2];\n  undefined1 local_1e [26];\n  local_20[0] = x;\n  memcpy(local_1e,y,0x1a);\n"
    variants = merge_adjacent_byte_arrays(source)
    assert "merge-byte-arrays-0" in variants
    merged = variants["merge-byte-arrays-0"]
    assert "undefined1 local_20 [28];" in merged
    assert "memcpy(local_20 + 2,y,0x1a);" in merged


def test_power_of_two_masks_can_use_equality_boundary_form():
    from tools.match_tune import mask_equality_tests

    source = """void f(char x)
{
  if ((x & 0x40) != 0) {
    g();
  }
  if ((x & 3) != 0) {
    h();
  }
}
"""
    variants = mask_equality_tests(source)
    assert "mask-equality-0" in variants
    assert "if ((x & 0x40) == 0x40)" in variants["mask-equality-0"]
    assert "if ((x & 3) == 3)" not in variants["mask-equality-0"]


def test_power_of_two_masks_cover_indexed_memory_expressions():
    from tools.match_tune import mask_equality_tests

    source = "  while (((&DAT_006e575c)[DAT_00717ca4 * 0x40] & 1) != 0) {\n"
    variants = mask_equality_tests(source)
    assert "mask-equality-0" in variants
    assert "((&DAT_006e575c)[DAT_00717ca4 * 0x40] & 1) == 1" in variants["mask-equality-0"]


def test_power_of_two_masks_do_not_rewrite_call_results():
    from tools.match_tune import mask_equality_tests

    assert mask_equality_tests("if (foo(x & 1) != 0) {\n") == {}


def test_additive_unit_products_rewrite_repeated_left_operands_together():
    from tools.match_tune import additive_unit_products

    source = "  f(x + y,x + y,z + x);"
    variants = additive_unit_products(source)
    assert "unit-product-left-0" in variants
    assert "f(x * 1 + y,x * 1 + y,z + x)" in variants["unit-product-left-0"]


def test_callee_parameter_widening_offers_full_width_prototypes():
    from tools.match_tune import callee_parameter_widening

    source = """int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00401230(byte param_1,short param_2);

void FUN_0045ee00(void)
{
  FUN_00406de0(1,2,3,4,5);
}
"""
    variants = callee_parameter_widening(source)
    assert "callee-width-0" in variants
    assert "undefined4 param_4,int param_5);" in variants["callee-width-0"]
    assert "callee-width-1" in variants
    assert "FUN_00401230(int param_1,short param_2);" in variants["callee-width-1"]
    assert "callee-width-2" in variants
    assert "FUN_00401230(byte param_1,int param_2);" in variants["callee-width-2"]


def test_variant_candidate_improvement_accepts_either_byte_or_shape_progress():
    from tools.match_tune import variant_candidate_improvement

    assert variant_candidate_improvement(0.9786, 0.9786, 0.9496, 0.9856) > 0
    assert variant_candidate_improvement(0.5, 0.98, 0.9, 0.9) > 0
    assert variant_candidate_improvement(0.9496, 0.9856, 0.9496, 0.9856) == 0


def test_oracle_loadstring_temp_rotations_reuse_existing_slots_in_a_new_order():
    from tools.match_tune import oracle_loadstring_temp_rotations

    source = """void FUN_00413280(void)
{
  int vv;
  int ff;
  int ss;
  int cc;

  LoadStringA(DAT_006f7348,1,&DAT_006dace0,0xff);
  vv = (int)&DAT_006dace0;
  FUN_0044e240(0,vv);
  LoadStringA(DAT_006f7348,2,&DAT_006dace0,0xff);
  ff = (int)&DAT_006dace0;
  FUN_0044e240(0,ff);
  LoadStringA(DAT_006f7348,3,&DAT_006dace0,0xff);
  ss = (int)&DAT_006dace0;
  FUN_0044e240(0,ss);
  LoadStringA(DAT_006f7348,4,&DAT_006dace0,0xff);
  cc = (int)&DAT_006dace0;
  FUN_0044e240(0,cc);
}
"""
    variants = oracle_loadstring_temp_rotations(source)
    rotated = variants["loadstring-temp-rotate-right-1"]
    assert "LoadStringA(DAT_006f7348,1,&DAT_006dace0,0xff);\n  cc = (int)&DAT_006dace0;\n  FUN_0044e240(0,cc);" in rotated
    assert "LoadStringA(DAT_006f7348,2,&DAT_006dace0,0xff);\n  vv = (int)&DAT_006dace0;\n  FUN_0044e240(0,vv);" in rotated
    assert "  int vv;\n  int ff;\n  int ss;\n  int cc;\n" in rotated


def test_byte_decrements_offer_direct_indexed_memory_decrements():
    from tools.match_tune import byte_decrements

    source = "  (&DAT_0069eb4b)[param_1 * 0xe78] = (&DAT_0069eb4b)[param_1 * 0xe78] + -1;\n"
    variants = byte_decrements(source)
    assert any("--(&DAT_0069eb4b)[param_1 * 0xe78];" in variant for variant in variants.values())
    assert any("(&DAT_0069eb4b)[param_1 * 0xe78]--;" in variant for variant in variants.values())


def test_concat31_call_arguments_drop_reconstructed_high_bytes():
    from tools.match_tune import concat31_call_arguments

    source = """  uVar1 = FUN_004f1c20(CONCAT31((int3)((uint)(param_1 * 0x39e) >> 8),
                                    (&DAT_0069eb48)[param_1 * 0xe78]));
"""
    variants = concat31_call_arguments(source)
    assert "concat-argument-0" in variants
    assert "FUN_004f1c20((&DAT_0069eb48)[param_1 * 0xe78])" in variants["concat-argument-0"]
    assert "CONCAT31" not in variants["concat-argument-0"]


def test_copy_propagated_zero_parameters_copy_the_first_zero():
    from tools.match_tune import copy_propagated_zero_parameters

    source = "  param_7 = 0;\n  param_6 = 0;\n"
    variants = copy_propagated_zero_parameters(source)
    assert variants == {"copy-zero-param-0": "  param_7 = 0;\n  param_6 = param_7;\n"}




def test_word_table_byte_offsets_offer_typed_indexing():
    from tools.match_tune import typed_table_indexing

    source = """  total = *(int *)(&DAT_0069ee24 + param_1 * 0xe78 + local_c * 4);
"""
    variants = typed_table_indexing(source)
    assert "typed-table-index-0" in variants
    assert "((int *)(&DAT_0069ee24 + param_1 * 0xe78))[local_c]" in variants["typed-table-index-0"]

    unchanged = typed_table_indexing("""  total = ((int *)(&DAT_0069ee24 + param_1 * 0xe78))[local_c];
""")
    assert unchanged == {}



def test_contiguous_local_frames_offer_struct_ordering():
    from tools.match_tune import frame_ordering_structs

    source = """void FUN_00401000(void)
{
  int first;
  int second;
  char buffer[8];

  first = second;
  buffer[0] = first;
}
"""
    variants = frame_ordering_structs(source)
    assert "frame-struct-forward" in variants
    forward = variants["frame-struct-forward"]
    assert """  struct {
    int first;
    int second;
    char buffer[8];
  } s;
""" in forward
    assert "first = second;" not in forward
    assert "s.first = s.second;" in forward
    assert "\n  buffer[0]" not in forward
    assert "s.buffer[0]" in forward

    reverse = variants["frame-struct-reverse"]
    assert reverse.index("int second;") < reverse.index("int first;")


def test_even_product_offsets_offer_factored_multiplication():
    from tools.match_tune import even_product_factorisation

    source = "  value = ((row + column * 0x10) * 3 - 3) * 2;\n"
    variants = even_product_factorisation(source)
    assert any("((row + column * 0x10) - 1) * 6" in variant for variant in variants.values())

    variants = even_product_factorisation("  x = param_1 * 2 - 15;\n")
    assert any("(param_1 - 8) * 2 + 1" in variant for variant in variants.values())


def test_oracle_variants_reintroduce_initialized_constant_scalars():
    from tools.match_tune import oracle_shape_variants

    source = """void FUN_00401000(void)
{
  undefined1 local_pad[4];

  FUN_00402000(0xd6,0x50,0x28,0x10);
  FUN_00403000(0xd6,0x49,0x28,0x23);
}
"""
    instructions = [
        (0, b"", "mov dword ptr [ebp - 4], 0xd6"),
        (1, b"", "mov eax, dword ptr [ebp - 4]"),
        (2, b"", "ret"),
    ]
    variants = oracle_shape_variants(source, instructions)
    variant = variants["oracle-constant-scalar-0-all"]
    assert "  int kk;\n" in variant
    assert "  kk = 0xd6;\n" in variant
    assert variant.count("kk") >= 4
    assert "FUN_00402000(kk,0x50,0x28,0x10);" in variant
    assert "FUN_00403000(kk,0x49,0x28,0x23);" in variant
    assert "local_pad" not in variant


def test_bounded_counter_loop_rewrites_ghidra_infinite_loop_shape():
    from tools.match_tune import bounded_counter_loops

    source = """int f(int x)
{
  int i;
  
  i = 0;
  while( true ) {
    if (i < 0xd) {
    }
    else {
      return 0xe;
    }
    if (x == i) break;
    i = i + 1;
  }
  return i;
}
"""
    variants = bounded_counter_loops(source)
    assert "bounded-counter-loop" in variants
    assert "for (i = 0; i < 0xd; i = i + 1) {" in variants["bounded-counter-loop"]
    assert "if (x == i) {\n      return i;\n    }" in variants["bounded-counter-loop"]
    assert variants["bounded-counter-loop"].endswith("  return 0xe;\n}\n")


def test_bounded_counter_loop_can_return_a_body_expression_at_the_hit():
    from tools.match_tune import bounded_counter_loops

    source = """int f(int x,int y)
{
  int i;
  
  i = 0;
  while( true ) {
    if (i < 0xd) {
    }
    else {
      return -1;
    }
    x = x + 1;
    if (y == x) break;
    i = i + 1;
  }
  return x;
}
"""
    variants = bounded_counter_loops(source)
    assert "for (i = 0; i < 0xd; i = i + 1) {" in variants["bounded-counter-loop"]
    assert "if (y == x) {\n      return x;\n    }" in variants["bounded-counter-loop"]
    assert variants["bounded-counter-loop"].endswith("  return -1;\n}\n")


def test_branching_global_toggle_moves_boolean_recompute_into_branches():
    from tools.match_tune import branching_global_toggles

    source = """void f(void)
{
  int x;
  
  if (DAT_0069c998 != 0) {
    x = 10;
  }
  else {
    x = 0xe0;
  }
  DAT_0069c998 = (uint)(DAT_0069c998 == 0);
}
"""
    variants = branching_global_toggles(source)
    out = variants["branching-global-toggle"]
    assert "x = 10;\n    DAT_0069c998 = 0;" in out
    assert "x = 0xe0;\n    DAT_0069c998 = 1;" in out
    assert "(uint)(DAT_0069c998 == 0)" not in out


def test_type_creator_frame_uses_text_slot_and_direct_result_test():
    from tools.match_tune import type_creator_frames

    source = """void f(void)
{
  int iVar1;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0x80000000;
  local_10 = 0x80000000;
  local_c = 0x13a;
  local_8 = 0xe2;
  LoadStringA(DAT_006f7348,0x25f1,&DAT_006dace0,0xff);
  iVar1 = FUN_004f78a0(5,&local_14,&DAT_006dace0,0x24,FUN_004f7540,FUN_00407550,0);
  if (iVar1 != 0) {
    FUN_004126e0();
  }
}
"""
    variants = type_creator_frames(source)
    out = variants["type-creator-frame"]
    assert "undefined4 text;" in out
    assert "s.text = (undefined4)&DAT_006dace0;" in out
    assert "if (FUN_004f78a0(5,&s.local_14,s.text,0x24" in out
    assert "iVar1" not in out

def test_sparse_switch_chain_rewrites_repeated_equality_ifs():
    from tools.match_tune import sparse_switch_chains

    source = """void f(int x)
{
  int y;

  if (x == 0) {
    y = 0xb4;
  }
  else if (x == 1) {
    y = 0x18;
  }
  else if (x == 2) {
    y = 4;
  }
  g(y);
}
"""
    variants = sparse_switch_chains(source)
    out = variants["sparse-switch-chain-0"]
    assert "switch (x) {" in out
    assert "case 0:\n    y = 0xb4;\n    break;" in out
    assert "case 1:\n    y = 0x18;\n    break;" in out
    assert "case 2:\n    y = 4;\n    break;" in out
    assert "else if" not in out



def test_loadstring_address_slots_materialise_cached_buffer_pointers():
    from tools.match_tune import loadstring_address_slots

    source = """void f(void)
{
  LoadStringA(h,1,&DAT_006dace0,0xff);
  draw(&DAT_006dace0,1,2,0);
  if (mode == 5) {
    LoadStringA(h,2,&DAT_006dace0,0xff);
    draw(&DAT_006dace0,3,2,0);
  }
  else {
    LoadStringA(h,3,&DAT_006dace0,0xff);
    draw(&DAT_006dace0,3,2,0);
  }
  LoadStringA(h,4,&DAT_006dace0,0xff);
  draw(&DAT_006dace0,4,2,0);
}
"""
    variants = loadstring_address_slots(source)
    assert "loadstring-slots-forward" in variants
    out = variants["loadstring-slots-forward"]
    assert "struct {" in out
    assert "char *slot0;" in out
    assert "s.slot0 = &DAT_006dace0;" in out
    assert "draw(s.slot0,1,2,0);" in out
    assert "draw(&DAT_006dace0" not in out
    reverse = variants["loadstring-slots-reverse"]
    assert reverse.index("char *slot3;") < reverse.index("char *slot0;")


def test_inverted_empty_if_guard_rewrites_positive_body():
    from tools.match_tune import inverted_empty_if_guards

    source = """void f(int x)
{
  if (x != -1) {
    g(x);
  }
}
"""
    variants = inverted_empty_if_guards(source)
    out = variants["inverted-empty-if-0"]
    assert "if (x == -1) {" in out
    assert "  }\n  else {\n    g(x);\n  }" in out
    assert "if (x != -1)" not in out


def test_sprintf_nested_format_calls_reclaim_outer_variadic_arguments():
    from tools.match_tune import sprintf_nested_format_calls

    source = """void f(void)
{
  undefined4 uVar2;
  char buf[200];

  uVar2 = FUN_004a63b0(cost);
  uVar2 = FUN_004a6370(total,price,uVar2);
  sprintf(buf,fmt,uVar2);
}
"""
    variants = sprintf_nested_format_calls(source)
    assert "sprintf-nested-format-calls" in variants
    out = variants["sprintf-nested-format-calls"]
    assert "sprintf(buf,fmt,FUN_004a6370(total),price,FUN_004a63b0(cost));" in out
    assert "uVar2 = FUN_004a6370" not in out
    assert "undefined4 uVar2;" not in out


def test_scalar_comparison_addressing_offers_stack_slot_order_variants():
    from tools.match_tune import scalar_comparison_addressing

    source = """int FUN_004d0090(int param_1,int param_2)
{
  int local_c;
  int local_8;

  for (local_c = 0; local_c < param_2; local_c++) {
    local_8 = local_8 + 1;
  }
  return local_8;
}
"""
    variants = scalar_comparison_addressing(source)
    assert "compare-address-left-0" in variants
    assert "for (local_c = 0; (&local_c)[0] < param_2; local_c++)" in variants["compare-address-left-0"]
    assert "compare-address-right-0" in variants
    assert "for (local_c = 0; local_c < (&param_2)[0]; local_c++)" in variants["compare-address-right-0"]


def test_scalar_comparison_addressing_supports_frame_struct_members():
    from tools.match_tune import scalar_comparison_addressing

    source = """int f(int param_2)
{
  struct {
    int length;
    long result;
  } local;

  if (local.result != local.length) {
    return 1;
  }
  return 0;
}
"""
    variants = scalar_comparison_addressing(source)
    assert "compare-address-left-0" in variants
    assert "(&local.result)[0] != local.length" in variants["compare-address-left-0"]
    assert "compare-address-right-0" in variants
    assert "local.result != (&local.length)[0]" in variants["compare-address-right-0"]


def test_indexed_call_zeroes_tune_call_multiplication_order_one_call_at_a_time():
    from tools.match_tune import indexed_call_zeroes

    source = """void f(void)
{
  DAT_00680410 = 0x1e - ((&DAT_006ac4f0)[FUN_004416b0((int)DAT_006dc7e0) * 0x4c] +
                         (&DAT_006ad160)[FUN_00441710((int)DAT_006dc7e0) * 0x4c]);
}
"""
    variants = indexed_call_zeroes(source)
    assert "indexed-call-zero-0" in variants
    assert "(&DAT_006ac4f0)[(FUN_004416b0((int)DAT_006dc7e0) + 0) * 0x4c]" in variants["indexed-call-zero-0"]
    assert "indexed-call-zero-1" in variants
    assert "(&DAT_006ad160)[(FUN_00441710((int)DAT_006dc7e0) + 0) * 0x4c]" in variants["indexed-call-zero-1"]


def test_nested_call_argument_splits_redistribute_flattened_outer_arguments():
    from tools.match_tune import nested_call_argument_splits

    source = """int FUN_00000010(int param_1,int param_2,int param_3,int param_4);
int FUN_00000020(int param_1);
void FUN_00000100(void)
{
  int first;
  int second;
  first = FUN_00000010(1,first,3,4);
  second = FUN_00000020(first + 7);
}
"""
    variants = nested_call_argument_splits(source)
    assert "nested-call-split-0-1" in variants
    assert "second = FUN_00000020(first + 7 + FUN_00000010(1),first,3,4);" not in variants["nested-call-split-0-1"]
    assert "second = FUN_00000020(FUN_00000010(1) + 7,first,3,4);" in variants["nested-call-split-0-1"]
    assert "int FUN_00000010();" in variants["nested-call-split-0-1"]


def test_local_array_sign_flips_offer_each_array_with_the_other_signedness():
    from tools.match_tune import local_array_sign_flips

    source = "void f(void)\n{\n  char local_16c [256];\n  byte abStack_20 [8];\n  int i;\n}\n"
    variants = local_array_sign_flips(source)
    assert "  unsigned char local_16c [256];\n" in variants["local-array-sign-0"]
    assert "  char abStack_20 [8];\n" in variants["local-array-sign-1"]
    assert len(variants) == 2


def test_final_case_breaks_restore_the_break_ghidra_drops_after_the_last_case():
    source = (
        "void f(void)\n{\n"
        "  switch(a) {\n"
        "  case 1:\n"
        "    x = 1;\n"
        "    break;\n"
        "  case 2:\n"
        "    x = 2;\n"
        "  }\n"
        "  switch(b) {\n"
        "  case 3:\n"
        "    return;\n"
        "  }\n"
        "}\n"
    )
    variants = match_tune.final_case_breaks(source)
    assert list(variants) == ["final-case-break"]
    assert "    x = 2;\n    break;\n  }\n  switch(b)" in variants["final-case-break"]
    assert "    return;\n  }\n}" in variants["final-case-break"]
    assert match_tune.final_case_breaks(variants["final-case-break"]) == {}
    assert match_tune.final_case_breaks in match_tune.RULES


def test_split_arrays_are_merged_back_up_to_the_next_local():
    source = (
        "void f(void)\n{\n"
        "  char local_6c [3];\n"
        "  undefined1 local_69;\n"
        "  HFILE local_8;\n"
        "  \n"
        "  local_69 = 0;\n"
        "  strcpy(local_6c,p);\n"
        "}\n"
    )
    variants = match_tune.split_array_merges(source)
    merged = variants["split-array-local_6c"]
    assert "  char local_6c [100];\n" in merged
    assert "local_69" not in merged
    assert "  local_6c[3] = 0;\n" in merged
    assert "HFILE local_8;" in merged
    assert match_tune.split_array_merges in match_tune.RULES


def test_zero_initialisers_are_offered_at_the_top_of_the_body():
    source = (
        "void f(void)\n{\n"
        "  int local_10;\n"
        "  int local_48;\n"
        "  \n"
        "  g();\n"
        "  local_10 = 0;\n"
        "  for (local_48 = 0; local_48 < 0x10; local_48 = local_48 + 1) {\n"
        "    h();\n"
        "  }\n"
        "}\n"
    )
    variants = match_tune.hoisted_zero_initialisers(source)
    first = variants["hoist-init-local_10"]
    assert first.index("  local_10 = 0;\n") < first.index("  g();")
    assert first.count("local_10 = 0;") == 1
    loop = variants["hoist-init-local_48"]
    assert loop.index("  local_48 = 0;\n") < loop.index("  g();")
    assert "for (; local_48 < 0x10;" in loop
    copied = variants["copy-init-local_48"]
    assert copied.index("  local_48 = 0;\n") < copied.index("  g();")
    assert "for (local_48 = 0; local_48 < 0x10;" in copied
    assert match_tune.hoisted_zero_initialisers in match_tune.RULES


def test_nested_positive_guards_can_merge_into_plain_and_inverted_conjunctions():
    source = (
        "void f(void)\n{\n"
        "  if (DAT_0069f2a1 == 0) {\n"
        "    if (FUN_004a8dd0(1,2,3) != 0) {\n"
        "      body();\n"
        "    }\n"
        "  }\n"
        "  after();\n"
        "}\n"
    )
    variants = match_tune.nested_guard_conjunctions(source)
    positive = variants["nested-guard-conjunction-0"]
    inverted = variants["nested-guard-inverted-0"]
    assert "if ((DAT_0069f2a1 == 0) && (FUN_004a8dd0(1,2,3) != 0))" in positive
    assert "body();" in positive
    assert "if (!((DAT_0069f2a1 == 0) && (FUN_004a8dd0(1,2,3) != 0)))" in inverted
    assert inverted.index("else") < inverted.index("body();")
    assert "\n    body();\n" in inverted
    assert match_tune.nested_guard_conjunctions in match_tune.RULES


def test_nested_guard_conjunctions_accept_multiline_conditions():
    source = (
        "void f(int param_1)\n{\n"
        "  if ((DAT_0069df04 == 1) &&\n"
        "     (DAT_0069def6 == 0)) {\n"
        "    if (((byte)(&DAT_0069eb58)[param_1] != 0) &&\n"
        "       (FUN_004417d0(param_1,0) != 0)) {\n"
        "      body();\n"
        "    }\n"
        "  }\n"
        "}\n"
    )
    variants = match_tune.nested_guard_conjunctions(source)
    assert variants
    inverted = variants["nested-guard-inverted-0"]
    assert "!((" in inverted
    assert "DAT_0069df04 == 1" in inverted
    assert "FUN_004417d0(param_1,0) != 0" in inverted
