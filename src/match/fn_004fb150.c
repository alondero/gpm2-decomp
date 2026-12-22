// MATCH: exact
// Oracle function at virtual address 0x004fb150.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0058a5f8;
extern int DAT_00638ba8;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004fb150(int param_1)
{
    int iVar1;
    int ff;

    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_0058a5f8 * 0x606 - -0x517 + DAT_00638ba8) == 6) {
        LoadStringA(DAT_006f7348, 0x3b3f, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_004433b0(iVar1, 0x9d, 0x83, 100, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x3b3e, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        FUN_004433b0(ff, 0x9d, 0x83, 100, 0);
    }
    FUN_00407de0(0x99, 0x80, 0x104, 0x93, 10, 0xb, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x99, 0x82, 0x69, 0x10);
    }
}
