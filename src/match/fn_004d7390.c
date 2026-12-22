// MATCH: exact
// Oracle function at virtual address 0x004d7390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_004de500(int param_1, int param_2);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void FUN_004d7390(void)
{
    int iVar1;
    int local_134;
    int ii;
    int vv;
    int ff;
    int ss;
    int cc;
    int cccc;
    char local_130 [300];

    local_134 = 1;
    FUN_0040bd30(0x1d);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x92c, &DAT_006e8a00, 0xff);
    iVar1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x3b3a, &DAT_006dace0, 0xff);
    ii = (int)&DAT_006dace0;
    FUN_004e4810(ii, iVar1, 0x5f, 0x38);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x92a, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_004039a0(ff, 0x5f, 0x4b, 0);
    DAT_006dd4f8 = 0xb;
    for (; local_134 < 0xf; local_134 = local_134 + 1) {
        cccc = FUN_004de500((int)DAT_006dc7e0, local_134);
        if (cccc == 0) {
            LoadStringA(DAT_006f7348, 0x9f6, &DAT_006dace0, 0xff);
            vv = (int)&DAT_006dace0;
            strcpy(local_130, vv);
        }
        else {
            LoadStringA(DAT_006f7348, 0x9f7, &DAT_006dace0, 0xff);
            cc = (int)&DAT_006dace0;
            sprintf(local_130, cc, cccc);
        }
        LoadStringA(DAT_006f7348, local_134 + 0x77, &DAT_006dace0, 0xff);
        ss = (int)&DAT_006dace0;
        FUN_004039a0(ss, 0x5f, local_134 * 0x10 + 0x50, 0);
        FUN_004039a0(local_130, 0x14a, local_134 * 0x10 + 0x50, 0);
    }
}
