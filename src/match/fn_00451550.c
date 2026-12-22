// MATCH: exact
// Oracle function at virtual address 0x00451550.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned int DAT_00692f64;
extern unsigned int DAT_00692f68;
extern unsigned int DAT_00695f0c;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00717610;
extern unsigned int DAT_00717614;
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_00451550(void)
{
    int iVar1;
    int ff;
    char local_68 [100];

    if (DAT_00717614 == 1) {
        LoadStringA(DAT_006f7348, DAT_00695f0c + 0x2580, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        strcpy(local_68, ff);
        iVar1 = FUN_00407d40(local_68, 0) + 10;
        FUN_004082b0(DAT_00692f64, DAT_00692f68 + 0x14, iVar1 + 2, 0x1e, 2);
        DAT_00717614 = 0;
        FUN_0044d6a0(DAT_00692f64, DAT_00692f68 + 0x14, iVar1 + 2, 0x14);
        DAT_00717610 = 9999;
    }
    KillTimer(DAT_006e932c, 0xc);
}
