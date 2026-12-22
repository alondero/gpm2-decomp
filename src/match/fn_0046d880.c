// MATCH: exact
// Oracle function at virtual address 0x0046d880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e5864;
extern unsigned int DAT_006e5868;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_0046d880(void)
{
    int iVar1;
    int iVar2;
    int ff;

    iVar1 = DAT_006e5864;
    iVar2 = DAT_006e5868;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b73, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_004039a0(ff, iVar1 + 0x1e, iVar2 + 1, 0);
}
