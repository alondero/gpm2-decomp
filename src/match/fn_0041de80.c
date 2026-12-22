// MATCH: exact
// Oracle function at virtual address 0x0041de80. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069d25e[];
extern char DAT_0069d260[];
extern char DAT_0069d262[];
extern char DAT_0069d264[];
extern char DAT_0069d266[];
extern char DAT_006ac4fc[];
extern char DAT_006ac4fe[];
extern char DAT_006ac500[];
extern char DAT_006ac502[];
extern char DAT_006ac504[];
extern char DAT_006ad16c[];
extern char DAT_006ad16e[];
extern char DAT_006ad170[];
extern char DAT_006ad172[];
extern char DAT_006ad174[];
extern char DAT_006b3d4c[];
extern char DAT_006b3d4e[];
extern char DAT_006b3d50[];
extern char DAT_006b3d52[];
extern char DAT_006b3d54[];
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();

int FUN_0041de80(int param_1, int param_2)
{
  int local_4;

  local_4 = FUN_00441650(param_1);
  switch (param_2) {
  case 4:
    return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((*(short *)(DAT_006b3d4e + local_4 * 0x4c) + 0)) + *(short *)(DAT_006b3d50 + local_4 * 0x4c)) + *(short *)(DAT_006b3d52 + local_4 * 0x4c)) + *(short *)(DAT_006b3d54 + local_4 * 0x4c)) + *(short *)(DAT_006b3d4c + local_4 * 0x4c);
  case 5:
    local_4 = FUN_004416b0(param_1);
    return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((*(short *)(DAT_006ac4fe + local_4 * 0x4c) + 0)) + *(short *)(DAT_006ac500 + local_4 * 0x4c)) + *(short *)(DAT_006ac502 + local_4 * 0x4c)) + *(short *)(DAT_006ac504 + local_4 * 0x4c)) + *(short *)(DAT_006ac4fc + local_4 * 0x4c);
  case 6:
    local_4 = FUN_00441710(param_1);
    return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((*(short *)(DAT_006ad16e + local_4 * 0x4c) + 0)) + *(short *)(DAT_006ad170 + local_4 * 0x4c)) + *(short *)(DAT_006ad172 + local_4 * 0x4c)) + *(short *)(DAT_006ad174 + local_4 * 0x4c)) + *(short *)(DAT_006ad16c + local_4 * 0x4c);
  case 7:
    local_4 = FUN_00441770(param_1);
    return (int)((unsigned int)(int)((unsigned int)(int)((unsigned int)((*(short *)(DAT_0069d260 + local_4 * 0x4e) + 0)) + *(short *)(DAT_0069d262 + local_4 * 0x4e)) + *(short *)(DAT_0069d264 + local_4 * 0x4e)) + *(short *)(DAT_0069d266 + local_4 * 0x4e)) + *(short *)(DAT_0069d25e + local_4 * 0x4e);
  }
}
