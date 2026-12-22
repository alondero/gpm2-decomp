// MATCH: exact
// Oracle function at virtual address 0x004a4af0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00695f00;
extern unsigned char DAT_006b4756;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004a42c0(void);

void FUN_004a4af0(int param_1)
{
    struct {
        char *slot2;
        char *slot1;
        char *slot0;
    } gg;
    int mm;
    int pp;
    int ww;
    int jj;

    mm = 0xd7;
    pp = mm;
    ww = 0;
    if (DAT_00695f00 != (void *)FUN_004a42c0) goto end;
    if (param_1 != 0) {
        FUN_0049d850(0x23, pp, 0x82, 100);
        FUN_0049d850(0x23, pp, 300, 0x20);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x3b4e, &DAT_006dace0, 0xff);
    gg.slot0 = &DAT_006dace0;
    FUN_004039a0(gg.slot0, 0x23, mm, 0);
    mm = mm + 0x14;
    DAT_006dd4f8 = 0xb;
    for (jj = 0; jj < 5; jj = jj + 1) {
        if (((1 << jj) & (unsigned int)DAT_006b4756) != 0) {
            LoadStringA(DAT_006f7348, jj + 0x262, &DAT_006dace0, 0xff);
            gg.slot1 = &DAT_006dace0;
            FUN_004039a0(gg.slot1, 0x3c, mm, 0);
            mm = mm + 0x10;
            ww = ww + 1;
        }
    }
    if (ww == 0) {
        LoadStringA(DAT_006f7348, 0x3b4f, &DAT_006dace0, 0xff);
        gg.slot2 = &DAT_006dace0;
        FUN_004039a0(gg.slot2, 0x3c, mm, 0);
    }
    if (param_1 != 0) {
        FUN_0044d6a0(0x23, pp, 0x82, 100);
        FUN_0044d6a0(0x23, pp, 300, 0x20);
    }
end:;
}
