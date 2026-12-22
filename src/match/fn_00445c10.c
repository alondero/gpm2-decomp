// MATCH: exact
// Oracle function at virtual address 0x00445c10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00445c10(void)
{
    int iVar1;
    int iVar2;

    FUN_00409ad0(DAT_006e8eec + 0x14, DAT_006be744 + 0x20, 400, 0xf, 0x400);
    if (DAT_0069c994 == 0) {
        LoadStringA(DAT_006f7348, 0x1250, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_00406de0(iVar1, 0x14, 0x20, 0, 0xdc);
    }
    else {
        LoadStringA(DAT_006f7348, 0x1251, &DAT_006dace0, 0xff);
        iVar2 = (int)&DAT_006dace0;
        FUN_00406de0(iVar2, 0x14, 0x20, 0, 0xdc);
    }
    FUN_0044d6a0(DAT_006e8eec + 0x14, DAT_006be744 + 0x20, 400, 0xf);
}
