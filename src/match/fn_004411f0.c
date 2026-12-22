// MATCH: exact
// Oracle function at virtual address 0x004411f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411340(int param_1);
int FUN_00441290(int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_004411f0(void)
{
    int iVar1;

    int local_8;

    FUN_00411340(0);
    FUN_0044ad40(2, 0xe, 1);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x11f9, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, DAT_006e8eec + 0x14, 0x4e, 0);
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00441290(local_8, 0);
    }
}
