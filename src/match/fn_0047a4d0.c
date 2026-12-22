// MATCH: exact
// Oracle function at virtual address 0x0047a4d0. Written by tools/match_decomp.py from the oracle's instructions.

extern unsigned char DAT_00680395;
extern int DAT_006f7344;
extern char DAT_00717f90[];
extern char DAT_00717fe8[];
extern char DAT_00718040[];
extern char DAT_00718098[];
extern unsigned char DAT_00718148;
extern int FUN_004091c0();
extern int FUN_0044d6a0();
extern int FUN_0049d850();

void FUN_0047a4d0(int param_1)
{

  if (DAT_00718148 != 0) {
    FUN_004091c0(0, *(int *)(DAT_00717f90 + DAT_00680395 * 4), *(int *)(DAT_00717fe8 + DAT_00680395 * 4), *(int *)(DAT_00718040 + DAT_00680395 * 4), *(int *)(DAT_00718098 + DAT_00680395 * 4), DAT_006f7344 + 0x4e20);
    DAT_00718148 = 0;
  }
  else {
    FUN_0049d850(*(int *)(DAT_00717f90 + DAT_00680395 * 4), *(int *)(DAT_00717fe8 + DAT_00680395 * 4), *(int *)(DAT_00718040 + DAT_00680395 * 4), *(int *)(DAT_00718098 + DAT_00680395 * 4));
    DAT_00718148 = 1;
  }
  if (param_1 != 0) {
    FUN_0044d6a0(*(int *)(DAT_00717f90 + DAT_00680395 * 4), *(int *)(DAT_00717fe8 + DAT_00680395 * 4), *(int *)(DAT_00718040 + DAT_00680395 * 4), *(int *)(DAT_00718098 + DAT_00680395 * 4));
  }
}
