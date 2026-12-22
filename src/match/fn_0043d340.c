// MATCH: exact
// Oracle function at virtual address 0x0043d340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);

void FUN_0043d340(void)
{
    int iVar1;

    FUN_00411340(0);
    LoadStringA(DAT_006f7348, 0x1178, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00406de0(iVar1, 0x14, 0x23, 0, 0xdc);
}
