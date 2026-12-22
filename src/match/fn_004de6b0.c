// MATCH: exact
// Oracle function at virtual address 0x004de6b0. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_005beb90[];
extern char DAT_005c80e0[];
struct block_42 { char bytes[42]; };

void FUN_004de6b0(int param_1)
{
  int local_8;
  int local_4_l;

  local_4_l = 0;
  for (local_8 = 0; *(short *)(DAT_005c80e0 + param_1 * 2) > local_8; local_8++) {
    if (((short (*)[21])(DAT_005beb90 + param_1 * 0xb7c))[local_8][0] >= 0) {
      *(struct block_42 *)(DAT_005beb90 + ((&param_1)[0] + 0) * 0xb7c + local_4_l * 0x2a) = *(struct block_42 *)(DAT_005beb90 + ((&param_1)[0] + 0) * 0xb7c + local_8 * 0x2a);
      local_4_l++;
    }
  }
  *(short *)(DAT_005c80e0 + param_1 * 2) = local_4_l;
}
