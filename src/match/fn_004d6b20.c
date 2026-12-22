// MATCH: partial (masked 97.8%, 6 differ)
// Oracle function at virtual address 0x004d6b20. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_0057b2ea;
extern char DAT_005c94a0[];
extern char DAT_005c94a4[];
extern int DAT_006b75f0;

int FUN_004d6b20(int param_1)
{
  int local_18_c;
  int local_14_c;
  int local_10_g;
  int local_c_h;
  int local_4_l;
  int local_8_m;

  local_10_g = *(int *)(DAT_005c94a0 + param_1 * 0xc);
  local_14_c = *(int *)(DAT_005c94a4 + param_1 * 0xc);
  for (local_4_l = 0; DAT_0057b2ea > local_4_l; local_4_l++) {
    if (param_1 != local_4_l && (((local_8_m = *(int *)(DAT_005c94a0 + local_4_l * 0xc), local_c_h = *(int *)(DAT_005c94a4 + local_4_l * 0xc), (local_8_m + 0) <= local_10_g) && local_8_m + 0x10 >= local_10_g && local_c_h <= local_14_c && local_c_h + 0x10 >= local_14_c) || (local_10_g + 0x10 >= local_8_m && local_10_g + 0x10 <= local_8_m + 0x10 && local_c_h <= local_14_c && local_c_h + 0x10 >= local_14_c) || (local_10_g + 0x10 >= local_8_m && local_10_g + 0x10 <= local_8_m + 0x10 && local_14_c + 0x10 >= local_c_h && local_c_h + 0x10 >= local_14_c + 0x10) || ((local_8_m + 0) <= local_10_g && local_8_m + 0x10 >= local_10_g && local_14_c + 0x10 >= local_c_h && local_c_h + 0x10 >= local_14_c + 0x10))) {
      return local_4_l + 1;
    }
  }
  local_8_m = local_10_g;
  local_c_h = local_14_c;
  for (local_4_l = 0; local_4_l < 4; local_4_l++) {
    local_10_g = local_8_m;
    local_14_c = local_c_h;
    switch (local_4_l) {
    case 1:
      local_10_g += 0x10;
      break;
    case 2:
      local_14_c += 0x10;
      break;
    case 3:
      local_10_g += 0x10;
      local_14_c += 0x10;
      break;
    }
    local_18_c = *(unsigned char *)(local_14_c * 0x280 + local_10_g + DAT_006b75f0);
    if (local_18_c > 0xc8) {
      return 5;
    }
    else {
      if (local_18_c > 0x80) {
        return 6;
      }
    }
  }
  return 0;
}
