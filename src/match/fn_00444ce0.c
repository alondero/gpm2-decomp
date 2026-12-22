// MATCH: exact
// Oracle function at virtual address 0x00444ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s_mtcstrip_pcx_00717288[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004126e0(void);
int FUN_004452f0(int param_1);

void FUN_00444ce0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_0040bd30(0x2d);
    FUN_004126e0();
    FUN_00411d80(s_mtcstrip_pcx_00717288, 0x24);
    for (; local_8 < 0xb; local_8 = local_8 + 1) {
        FUN_004452f0(local_8);
    }
    DAT_006dd4f8 = 10;
    LoadStringA(DAT_006f7348, 0x1248, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, 10, 3, 7);
}
