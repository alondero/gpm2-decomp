// MATCH: exact
// Oracle function at virtual address 0x00447270.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00447270(int param_1)
{
    int iVar1;

    DAT_006dd4f8 = 0xdc;
    FUN_00409ad0(0x1d, 0x33, 0x14a, 0x10, 0x400);
    LoadStringA(DAT_006f7348, DAT_0069c99c + 0x3b34, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, 0x1d, 0x33, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x1d, 0x33, 0x14a, 0x10);
    }
}
