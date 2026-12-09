// MATCH: exact
// Oracle function at virtual address 0x004df7b0. Written by tools/match_auto.py.

extern int DAT_0069c994;
extern int DAT_0071a8fc;
extern int DAT_0071a900;
extern int DAT_0071a904;
int FUN_0040bd00();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_0044fe20();
int FUN_004508b0();
int FUN_004df870();
int FUN_004e0580();

void FUN_004df7b0()
{
    DAT_0069c994 = 0;
    FUN_0044e0e0(FUN_004df870, FUN_004e0580, FUN_0040bd00);
    FUN_0044e240(0, &DAT_0071a8fc, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071a900, 0x1f4, 0x199, 0, 0x4027, 0, 5, 0);
    FUN_0044e240(0, &DAT_0071a904, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
    FUN_0044fe20(3, 0);
    FUN_004508b0();
    FUN_0044ead0(0);
}
