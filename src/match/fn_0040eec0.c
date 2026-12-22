// MATCH: exact
// Oracle function at virtual address 0x0040eec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern unsigned char DAT_006ba680;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7350;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044b000(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040eec0(int param_1, int param_2)
{
    int iVar1;

    if (param_2 != 0) {
        FUN_0044b000((param_1 / 0xe) * 0xc3 + 0x4e, (param_1 % 0xe) * 0x14 + 0x42, 0x8c, 0x14, 0x700);
    }
    FUN_004091c0((unsigned int)(unsigned char)(&DAT_006ba680)[param_1 * 2] * 2 + 1, (param_1 / 0xe) * 0xc3 + 0x1e,
        (param_1 % 0xe) * 0x14 + 0x42, 0x14, 0x14, DAT_006f7350);
    if (DAT_0069c994 == param_1) {
        DAT_006dd4f8 = 0xdc;
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    LoadStringA(DAT_006f7348, (unsigned char)(&DAT_006ba680)[param_1 * 2] + 0x2580, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, (param_1 / 0xe) * 0xc3 + 0x4e, (param_1 % 0xe) * 0x14 + 0x42, 0);
    if (param_2 != 0) {
        FUN_0044d6a0((param_1 / 0xe) * 0xc3 + 0x1e, (param_1 % 0xe) * 0x14 + 0x42, 0xc3, 0x14);
    }
}
