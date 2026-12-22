// MATCH: exact
// Oracle function at virtual address 0x0045ee00.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a6;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned char DAT_006e574c;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();

void FUN_0045ee00(unsigned int param_1, int param_2)
{
    int iVar1;
    int ff;
    int ss;
    char local_2c [40];

    if (param_2 != 0) {
        FUN_00409ad0(DAT_006e8eec + 0x14, param_1 * 0x12 - -0x32 + DAT_006be744, 0x118, 0x12, 0x700);
    }
    iVar1 = *(int *)(&DAT_006e574c + (param_1 + 2) * 0x40);
    if (param_1 + 0 == DAT_0069c994) {
        DAT_006dd4f8 = -0x24;
    }
    else {
        DAT_006dd4f8 = 11;
    }
    FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[iVar1 * 0xe78] * 0x14, 0x14,
        param_1 * 0x12 + 0x32, 0, (int)DAT_006dd4f8);
    if ((&DAT_0069eb3b)[iVar1 * 0xe78] == 2) {
        LoadStringA(DAT_006f7348, 0x17a5, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        sprintf(local_2c, ff);
    }
    else {
        LoadStringA(DAT_006f7348, 0x1ac4, &DAT_006dace0, 0xff);
        ss = (int)&DAT_006dace0;
        sprintf(local_2c, ss, (unsigned char)(&DAT_0069f2a6)[iVar1 * 0xe78] + 1);
    }
    FUN_00406de0(local_2c, 0xeb, param_1 * 0x12 + 0x32, 0, (int)DAT_006dd4f8);
    if (param_2 != 0) {
        FUN_0044d6a0(DAT_006e8eec + 0x14, param_1 * 0x12 - -0x32 + DAT_006be744, 0x118, 0x12);
    }
}
