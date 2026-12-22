// MATCH: exact
// Oracle function at virtual address 0x00413280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern int DAT_0071760c;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_004134c0(void);
int FUN_004148c0(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);

void FUN_00413280(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;
    int tt;

    if (DAT_00645d02 == 10) {
        FUN_0044e0e0(FUN_004134c0, FUN_004148c0, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_004134c0, FUN_004148c0, FUN_0040bd00);
    }
    LoadStringA(DAT_006f7348, 0x18e2, &DAT_006dace0, 0xff);
    pp = (int)&DAT_006dace0;
    FUN_0044e240(0, pp, 0x154, 0x1a9, 3, 0x6e, 1, 0, 0);
    LoadStringA(DAT_006f7348, 0x18e3, &DAT_006dace0, 0xff);
    mm = (int)&DAT_006dace0;
    FUN_0044e240(0, mm, 0x1c2, 0x1a9, 3, 0x6c, 1, 0, 0);
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    jj = (int)&DAT_006dace0;
    FUN_0044e240(0, jj, 0x230, 0x1a9, 2, 0x6f, 1, 0, 0);
    LoadStringA(DAT_006f7348, 0xcb, &DAT_006dace0, 0xff);
    gg = (int)&DAT_006dace0;
    FUN_0044e240(0, gg, 5, 0x183, 3, 0x31, 0, 0, 0);
    LoadStringA(DAT_006f7348, 0xcb, &DAT_006dace0, 0xff);
    ww = (int)&DAT_006dace0;
    FUN_0044e240(0, ww, 0xdd, 0x183, 3, 0x32, 0, 0, 0);
    LoadStringA(DAT_006f7348, 0xcb, &DAT_006dace0, 0xff);
    tt = (int)&DAT_006dace0;
    FUN_0044e240(0, tt, 0x1b0, 0x183, 3, 0x33, 0, 0, 0);
    if (DAT_006dc7e0 != DAT_006e8b04) {
        FUN_00450010(DAT_0071760c - 3);
        FUN_00450010(DAT_0071760c - 2);
        FUN_00450010(DAT_0071760c - 1);
    }
    FUN_0044ead0(0);
}
