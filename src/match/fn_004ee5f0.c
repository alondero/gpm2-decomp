// MATCH: partial (masked 95.1%, 2 differ)
// Oracle function at virtual address 0x004ee5f0. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_005b03d8;

void FUN_004ee5f0(int param_1, int param_2, char param_3, short param_4)
{
  int local_4;

  local_4 = DAT_005b03d8;
  local_4 += param_2 * 0x140;
  local_4 += param_1;
  while (param_4-- != 0) {
    *(char *)(local_4) = param_3;
    local_4++;
  }
}
