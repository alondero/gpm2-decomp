// MATCH: exact
// Oracle function at virtual address 0x004e2cc0. Written by tools/match_auto.py.

extern int DAT_0069c998;
extern int DAT_0071aa8c;
extern int DAT_0071aa90;
int FUN_0040bd00();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004e2d40();
int FUN_004e33a0();

void FUN_004e2cc0()
{
    DAT_0069c998 = 0;
    FUN_0044e0e0(FUN_004e2d40, FUN_004e33a0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_0071aa8c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071aa90, 0x23a, 0x167, 0, 0x67, 0, 9, 0);
    FUN_0044ead0(0);
}
