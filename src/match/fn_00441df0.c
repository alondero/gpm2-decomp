// MATCH: exact
// Oracle function at virtual address 0x00441df0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int FUN_00441e90(int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00441df0(void)
{
    int iVar1;

    int local_8;

    FUN_0040bd30(99);
    FUN_00411340(0);
    FUN_0044ad40(2, 0x11, 1);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x120d, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, DAT_006e57a4, 0x38, 0);
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_00441e90(local_8, 0);
    }
}
