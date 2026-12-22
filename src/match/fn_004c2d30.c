// MATCH: exact
// Oracle function at virtual address 0x004c2d30. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069ee9c[];
extern char DAT_0069eea0[];
extern char DAT_0069eeb4[];
extern char DAT_0069eeb8[];
extern char DAT_0069eecc[];
extern char DAT_0069eed0[];
extern char DAT_006ac4f0[];
extern char DAT_006ac4fe[];
extern char DAT_006ac500[];
extern char DAT_006ac502[];
extern char DAT_006ac504[];
extern char DAT_006ad160[];
extern char DAT_006ad16e[];
extern char DAT_006ad170[];
extern char DAT_006ad172[];
extern char DAT_006ad174[];
extern char DAT_006b3d40[];
extern char DAT_006b3d4e[];
extern char DAT_006b3d50[];
extern char DAT_006b3d52[];
extern char DAT_006b3d54[];
struct block_8 { char bytes[8]; };
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();

struct block_8 FUN_004c2d30(int param_1, int param_2)
{
  int local_18_b;
  int local_14_b;
  int local_10_f;
  char local_c_g[4];
  short local_8;
  int local_4_l;

  local_14_b = FUN_00441650(param_1);
  local_18_b = *(char *)(DAT_006b3d40 + local_14_b * 0x4c) * 0xa;
  local_18_b += *(short *)(DAT_006b3d4e + local_14_b * 0x4c);
  local_18_b += *(short *)(DAT_006b3d50 + local_14_b * 0x4c) * 2;
  local_18_b += *(short *)(DAT_006b3d52 + local_14_b * 0x4c) * 3;
  local_18_b += *(short *)(DAT_006b3d54 + local_14_b * 0x4c) * 5;
  local_18_b = (unsigned int)(*(short *)(DAT_0069eea0 + param_1 * 0xe78 + param_2 * 2) * *(short *)(DAT_0069ee9c + param_1 * 0xe78) * local_18_b) / 0x190;
  local_14_b = FUN_004416b0(param_1);
  local_4_l = *(char *)(DAT_006ac4f0 + local_14_b * 0x4c) * 0xf;
  local_4_l += *(short *)(DAT_006ac4fe + local_14_b * 0x4c);
  local_4_l += *(short *)(DAT_006ac500 + local_14_b * 0x4c) * 2;
  local_4_l += *(short *)(DAT_006ac502 + local_14_b * 0x4c) * 5;
  local_4_l += *(short *)(DAT_006ac504 + local_14_b * 0x4c) * 7;
  local_4_l = (unsigned int)(*(short *)(DAT_0069eeb8 + param_1 * 0xe78 + param_2 * 2) * *(short *)(DAT_0069eeb4 + param_1 * 0xe78) * local_4_l) / 0x190;
  local_14_b = FUN_00441710(param_1);
  local_10_f = *(char *)(DAT_006ad160 + local_14_b * 0x4c) * 5;
  local_10_f += *(short *)(DAT_006ad16e + local_14_b * 0x4c);
  local_10_f += *(short *)(DAT_006ad170 + local_14_b * 0x4c) * 2;
  local_10_f += *(short *)(DAT_006ad172 + local_14_b * 0x4c) * 5;
  local_10_f += *(short *)(DAT_006ad174 + local_14_b * 0x4c) * 0xa;
  local_10_f = (unsigned int)(*(short *)(DAT_0069eed0 + param_1 * 0xe78 + param_2 * 2) * *(short *)(DAT_0069eecc + param_1 * 0xe78) * local_10_f) / 0x190;
  *(short *)local_c_g = local_18_b;
  local_8 = local_4_l;
  *(short *)((local_c_g + 2)) = local_10_f;
  return *(struct block_8 *)local_c_g;
}
