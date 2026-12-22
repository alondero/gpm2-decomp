// MATCH: exact
// Oracle function at virtual address 0x0040e2d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);

void FUN_0040e2d0(void)
{
    int iVar1;
    int ff;
    int ss;

    LoadStringA(DAT_006f7348, 0x12b7, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00406de0(iVar1, 0x14, 0x28, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x2439, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_00406de0(ff, 0x14, 0x58, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x3b13, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_00406de0(ss, 0x14, 0x88, 0, 0xdc);
}
