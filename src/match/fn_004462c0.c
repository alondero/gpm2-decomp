// MATCH: exact
// Oracle function at virtual address 0x004462c0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006daf00;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00411410(int param_1, int param_2);
int FUN_00411bf0(unsigned char *param_1);
int strcpy();

void FUN_004462c0(void)
{
    int iVar1;
    int ff;
    int ss;
    char local_68 [100];

    FUN_0040bd30(99);
    FUN_00411410(0x16, 0x122, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x125d, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    iVar1 = FUN_004039a0(ff, 0x1c, 0x22, 4);
    strcpy(local_68, &DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14);
    FUN_00411bf0(local_68);
    FUN_004039a0(local_68, iVar1 + 4, 0x22, 6);
    LoadStringA(DAT_006f7348, 0x125e, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_00406de0(ss, 0x1c, 0x50, 0, 0xdc);
    FUN_004091c0(0, 0x10b, 0x8a, 0x20, 0x20, &DAT_006daf00);
}
