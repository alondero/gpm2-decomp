// MATCH: exact
// Oracle function at virtual address 0x0040ec50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_0040ee70(void);
int FUN_0040f750(void);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_0040ec50(void)
{
    int ff;
    int ss;
    FUN_0040bd30(0x38);
    FUN_0044ad40(7, 7, 1);
    FUN_0044ad40(8, 8, 1);
    FUN_0044ad40(9, 9, 1);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x21f9, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_004039a0(ff, 0x1e, 0x2a, 4);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1d62, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_004039a0(ss, 0x37, 0x172, 0);
    FUN_0040ee70();
    FUN_0040f750();
}
