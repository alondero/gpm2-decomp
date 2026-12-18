"""Unit tests for the line-targeted simultaneous-merge solver and 2026-12-18 acceleration upgrades."""

from tools import match, match_debug, match_ghidra, match_solve


def test_fast_opcodes_matches_equal_and_diff_regions():
    a = ["mov eax, %d" % i for i in range(600)]
    b = list(a)
    b[150] = "xor eax, eax"
    b[450] = "inc eax"
    ops = match.fast_opcodes(a, b)
    same = sum(a1 - a0 for tag, a0, a1, _, _ in ops if tag == "equal")
    assert same == 598


def test_masked_instruction_text_masks_jump_table_bases():
    assert match.masked_instruction_text((0, b"", "jmp dword ptr [eax*4 + 0x47ffe6]")) == "jmp dword ptr [eax*4 + <table_va>]"
    assert match.masked_instruction_text((0, b"", "jmp dword ptr [ecx*4 + 0x00523c10]")) == "jmp dword ptr [ecx*4 + <table_va>]"


def test_pack_frame_struct_lays_out_locals_at_exact_oracle_offsets():
    source = (
        "int FUN_00401000(int x)\n"
        "{\n"
        "  int a;\n"
        "  short s;\n"
        "  char buf[10];\n"
        "  int b;\n"
        "\n"
        "  a = x;\n"
        "  s = (short)a;\n"
        "  buf[0] = (char)s;\n"
        "  b = a + 1;\n"
        "  return b;\n"
        "}\n"
    )
    layout = {
        "buf": (-12, -20, 3),
        "s": (-16, -10, 2),
        "a": (-4, -8, 4),
        "b": (-8, -4, 3),
    }
    records = {"x": 8, "a": -4, "b": -8, "buf": -12, "s": -16}
    packed = match_debug.pack_frame_struct(source, 0x00401000, layout, records)
    assert packed is not None
    assert "#pragma pack(push, 1)" in packed
    assert "char buf[10];" in packed
    assert "short s;" in packed
    assert "_f.a = x;" in packed
    assert "_f.buf[0] = (char)_f.s;" in packed
    # Order inside struct must match ascending wanted offsets: buf (-20), s (-10), a (-8), b (-4)
    assert packed.index("char buf[10];") < packed.index("short s;") < packed.index("int a;") < packed.index("int b;")


def test_diagnose_line_diff_detects_common_vc2_idioms():
    hints_for = match_debug.diagnose_line_diff(
        "while (i < 10) {",
        ["- 00401010  jmp 0x401020", "- 00401015  inc dword ptr [ebp - 4]"],
    )
    assert any("for-loop" in h for h in hints_for)
    hints_rep = match_debug.diagnose_line_diff(
        "for (i = 10; i != 0; i--)",
        ["- 00401010  rep movsd dword ptr es:[edi], dword ptr [esi]"],
    )
    assert any("rep movs" in h for h in hints_rep)
    hints_sign = match_debug.diagnose_line_diff(
        "x = *p;",
        ["- 00401010  movsx eax, byte ptr [eax]", "+ 00401010  movzx eax, byte ptr [eax]"],
    )
    assert any("signed vs unsigned" in h for h in hints_sign)


def test_collapse_rep_movs_replaces_copy_loop_and_prunes_dead_locals():
    body = (
        "void FUN_00401000(void)\n"
        "{\n"
        "  int iVar3;\n"
        "  undefined4 *puVar4;\n"
        "  undefined4 *puVar5;\n"
        "  puVar4 = &DAT_005ca0b0;\n"
        "  puVar5 = &DAT_006ac440;\n"
        "  for (iVar3 = 0x25; iVar3 != 0; iVar3 = iVar3 + -1) {\n"
        "    *puVar5 = *puVar4;\n"
        "    puVar4 = puVar4 + 1;\n"
        "    puVar5 = puVar5 + 1;\n"
        "  }\n"
        "}\n"
    )
    out, sizes = match_ghidra.collapse_rep_movs(body)
    assert sizes == {0x25 * 4}
    assert "*(_copy_148 *)(&DAT_006ac440) = *(_copy_148 *)(&DAT_005ca0b0);" in out
    assert "iVar3" not in out
    assert "puVar4" not in out
    assert "puVar5" not in out


def test_convert_while_to_for_rewrites_counter_loop():
    body = (
        "void FUN_00401000(void)\n"
        "{\n"
        "  local_1c = 0;\n"
        "  while (local_1c < 0x27) {\n"
        "    foo(local_1c);\n"
        "    local_1c = local_1c + 1;\n"
        "  }\n"
        "}\n"
    )
    out = match_ghidra.convert_while_to_for(body)
    assert "for (local_1c = 0; local_1c < 0x27; local_1c = local_1c + 1) {" in out
    assert "while" not in out


def test_normalise_body_rewrites_builtin_strncpy_ftol_and_ram0x():
    body = "builtin_strncpy(a, b, 4); x = ftol(); y = ram0x0057b2a6;\n"
    out = match_ghidra.normalise_body(body)
    assert "strncpy(a, b, 4);" in out
    assert "_ftol();" in out
    assert "DAT_0057b2a6;" in out


def test_apply_patches_and_select_non_overlapping():
    lines = ["line1\n", "line2\n", "line3\n", "line4\n"]
    p1 = match_solve.Patch(1, 1, "LINE1\n", "p1")
    p2 = match_solve.Patch(1, 2, "OVERLAP\n", "p2")
    p3 = match_solve.Patch(3, 4, "LINE34\n", "p3")
    chosen = match_solve.select_non_overlapping([(10, p1), (8, p2), (5, p3)])
    assert [p.name for p in chosen] == ["p1", "p3"]
    assert match_solve.apply_patches(lines, chosen) == "LINE1\nline2\nLINE34\n"


def test_line_patches_handles_compound_conditions_and_for_headers():
    lines = [
        "  if ((f.row >= 0) && (DAT_0057b2ea > f.row)) {\n",
        "  for (i = 0; i < n; i = i + 1) {\n",
        "  if ((flags & 0x40) != 0) {\n",
    ]
    p_cmp = match_solve.line_patches(lines, 1, ["- 00401000  cmp eax, edx", "+ 00401000  cmp edx, eax"])
    assert any("DAT_0057b2ea > (f.row + 0)" in p.text for p in p_cmp)
    p_for = match_solve.line_patches(lines, 2, ["- 00401000  cmp eax, edx", "+ 00401000  cmp edx, eax"])
    assert any("i++" in p.text for p in p_for)
    p_bit = match_solve.line_patches(lines, 3, ["- 00401000  test byte ptr [0x600000], 0x40"])
    assert any("(flags & 0x40) == 0x40" in p.text for p in p_bit)


def test_match_plan_build_shards_are_disjoint_and_snake_balanced():
    from tools import match_plan
    rem = [
        {"va": 0x401000 + i * 0x10, "va_hex": "0x%08x" % (0x401000 + i * 0x10),
         "bytes": (20 - i) * 100, "diffs": 10, "roi": (20 - i) * 10.0, "kind": "starter"}
        for i in range(16)
    ]
    shards = match_plan.build_shards(rem, shard_count=4, per_shard=4)
    assert len(shards) == 4
    seen = [item["va"] for shard in shards for item in shard]
    assert len(seen) == len(set(seen)) == 16
    totals = [sum(item["bytes"] for item in shard) for shard in shards]
    assert max(totals) - min(totals) <= 200

