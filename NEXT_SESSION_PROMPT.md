# Next session

Milestone 6 is active. Match total remains 705/2277 functions (30.96%; 6.32%
of code bytes). Latest verified slice: DAT_00651474 release-timeout completion ordering.

## Current position

- Both DAT_00651474 completion consumers are now integrated. The pre-scan
  >5999 timeout branch runs before active-count scanning; the mode-two
  empty-field branch runs after that scan when its oracle gates are met.
- Timeout executable evidence observes counter=6000 depth=1 timer=2 screen=1
  fia=1 prepare=1 close=2 dialog=1 results=1 backing=live followed by scanned=0.
- Network-zero, session-five, session-four and mode-two empty-field completion
  gates are integrated.
- Frame active-count scan/copy ordering, state-0x8c component damage,
  frame-entry reset/erase ownership, FIA popup-close ownership, substitution
  queues, crash display ordering, fuel scaling, replacement counters, severe
  queue production, state-0x80 incident/radio production and network packet
  root dispatch are integrated.
- The large remaining FUN_004fc400 tail, FUN_004a8f30/FUN_004ab0e0 internals,
  network transport internals, child-window handle ownership, collision/contact
  ordering and pre-frame renderer/commentary ownership remain open.

## Immediate next steps

1. Implement FUN_004a8f30 test-first as the next small completion-display
   seam. Oracle pseudocode is analysis/ghidra/baseline-initial/functions/
   fn_4a8f30.c: FUN_004f4b30; conditional FUN_00523130 when network primary is
   nonzero; FUN_00411d80("dumgame.pcx",0x104); clear 39 dwords at 0x0067db30;
   copy dword 0x006be738 to 0x006dc704; select registration callbacks
   FUN_004a9420/FUN_004aa050/FUN_00407550 unless both network dwords are
   nonzero, otherwise FUN_004a9d50/FUN_004aa050/FUN_00407550; create the
   FUN_0044e240 control; when param is nonzero run FUN_00450010 and
   FUN_00509e50; FUN_0044ead0(0); write word 0x00651b48=param; capture through
   FUN_004f7d80(0,dword 0x006e932c); final FUN_00523130. Shell backing already
   exists as race_qualifying_seen67db30, dword6be738, dword6dc704,
   dword6e932c and word651b48. Timeout mode-two calls this with param zero,
   then FUN_004a8f00 overwrites word 0x00651b48 to one.
2. Use oracle evidence rather than widening test overrides.
3. Keep BOOTABLE-SHELL.md and RACE-CAR-STATE.md precise about genuine versus
   controlled behavior.
4. Run python tools/verify.py --fast, update PROGRESS.html, commit and push;
   leave the three analysis/ artifacts out.
