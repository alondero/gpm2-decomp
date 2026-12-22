// MATCH: exact
// Oracle function at virtual address 0x0043bc80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411410(int param_1, int param_2);

void FUN_0043bc80(void)
{
    int iVar1;

    FUN_0040bd30(99);
    FUN_00411410(0x16, 0xd8, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x113a, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, 0x22, 0x22, 4);
}
