# Next session

Match total: 974/2277 functions (42.78%; 144,585/1,262,784 game-code bytes,
11.45%). The user's target remains a `python tools/match.py next --closest`
queue head below 80%; the current head is still about 95%, so keep consuming
the closest queue. Read `docs/MATCHING.md` before editing functions.

## Fast lane

1. Run `python tools/match.py next --closest`. At handoff it starts with
   FUN_004108b0 (95.3%), FUN_004cba90 (94.4%), FUN_0045e230 (94.1%),
   FUN_004940e0 (93.9%) and FUN_00467c90 (93.5%).
2. `tools/match_tune.py` is the automation lane, but the last 15-function run
   found no exacts. Use small batches and no more than about `--jobs 4`.
   Check for duplicate tuner/verify processes before starting another run.
3. Recent proven manual rewrites worth generalising or looking for first:
   - reverse an addition operand (`0xdc + local[...]`) when VC++ must load a
     memory value instead of folding a constant;
   - add `+ 0` to one side of a comparison when operand order is wrong
     (`local < DAT + 0` proved FUN_004572b0 exact);
   - cache repeated global addresses in a temporary after `LoadStringA`;
   - merge adjacent byte arrays when Ghidra split one contiguous stack buffer.
4. The last two ideas now have test-first tuner rules:
   `zero_added_comparison_operands` and `merge_adjacent_byte_arrays`. The
   prioritiser also recognises constant-address spills. `tests/test_match_tune.py`
   had 92 passing tests before handoff.
5. FUN_004f8630 is a partial source, not exact. Its remaining problem is stack
   slot ordering: the parameter copy lands at `[ebp - 4]` while the oracle puts
   it at `[ebp - 8]` and the device-context handle at `[ebp - 4]`. Declaration
   order and block scope did not fix it. Either finish or remove/rework it.
6. FUN_004e7d60 is also partial, not exact. Try a separate branch temporary
   copied into the second local before the switch; declaration order alone did
   not reproduce the oracle's two-slot pattern.
7. Leave the three pre-existing untracked `analysis/` artifacts uncommitted.

## Handoff

Run `python tools/verify.py --fast`, refresh PROGRESS.html with
`python tools/match.py status --progress-html`, replace this file, commit and push.
