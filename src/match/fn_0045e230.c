// MATCH: exact
// Oracle function at virtual address 0x0045e230.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_00680f7c;
extern unsigned int DAT_00680f80;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0045e230(unsigned char param_1)
{
    int iVar1;
    int iVar2;
    unsigned int uVar1;
    char local_2c [40];

    if (param_1 != 0) {
        FUN_0049d850(0x50, 0x5a, 0xdc, 0x46);
    }
    FUN_00476150(0x50, 0x5d, 0x96, 0x14, DAT_00680f80, 0xeb, 0xc);
    FUN_00476150(0x50, 0x79, 0x96, 0x14, DAT_00680f7c, 0xeb, 0xc);
    DAT_006dd4f8 = 0xb;
    uVar1 = DAT_00680f80;
    LoadStringA(DAT_006f7348, 0x1a94, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    sprintf(local_2c, iVar1, uVar1);
    FUN_004433b0(local_2c, 0xec, 0x62, 0x28, 0);
    uVar1 = DAT_00680f7c;
    LoadStringA(DAT_006f7348, 0x1a94, &DAT_006dace0, 0xff);
    iVar2 = (int)&DAT_006dace0;
    sprintf(local_2c, iVar2, uVar1);
    FUN_004433b0(local_2c, 0xec, 0x7e, 0x28, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x50, 0x5a, 0xdc, 0x46);
    }
}
