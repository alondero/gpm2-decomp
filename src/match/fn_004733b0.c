// MATCH: exact
// Oracle function at virtual address 0x004733b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0040bd30(char param_1);
int FUN_00473450(void);

void FUN_004733b0(void)
{
    int iVar1;
    int ff;
    int ss;

    FUN_0040bd30(0x18);
    LoadStringA(DAT_006f7348, 0x3afe, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    iVar1 = FUN_00406de0(ff, 0x1e, 0x40, 4, 0xb) + 10;
    LoadStringA(DAT_006f7348, 0x3aff, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_00406de0(ss, iVar1, 0x40, 6, 0xb);
    FUN_00473450();
}
