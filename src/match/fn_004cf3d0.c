// MATCH: exact
// Oracle function at virtual address 0x004cf3d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406770(unsigned char param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004c3df0(void);
int FUN_004cf4c0(void);
int FUN_004cf780(void);

void FUN_004cf3d0(void)
{
    int iVar1;
    int ff;

    iVar1 = FUN_004417d0((int)DAT_006dc7e0, *(unsigned int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c)) - 1;
    if (((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 17) &&
        ((iVar1 < 0 || ((int)(unsigned char)(&DAT_006adb29)[iVar1 * 0xae] > 0)))) {
        FUN_004c3df0();
    }
    else {
        LoadStringA(DAT_006f7348, 0x1b6c, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        FUN_00405b30(ff, 0x1e0, 0x100, 0, FUN_004cf4c0, FUN_004cf780);
        FUN_00405c90(1);
        FUN_00406770(0);
    }
}
