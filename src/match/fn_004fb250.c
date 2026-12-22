// MATCH: exact
// Oracle function at virtual address 0x004fb250.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0069ec0c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004fb250(int param_1)
{
    int iVar1;

    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, (unsigned char)(&DAT_0069ec0c)[DAT_006dc7e0 * 0xe78] + 0x1d93, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004433b0(iVar1, 0x9d, 0x99, 100, 0);
    FUN_00407de0(0x99, 0x96, 0x104, 0xa9, 10, 0xb, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x99, 0x98, 0x69, 0x16);
    }
}
