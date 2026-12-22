// MATCH: exact
// Oracle function at virtual address 0x004a6590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0066d410;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004a5ce0(int param_1, int param_2);

void FUN_004a6590(void)
{
    struct {
        int hh;
        int gg;
        int dd;
        int aa;
        int mm;
        int nn;
        int bb;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int local_8;
    } frame;

    frame.local_8 = 0;
    FUN_0040bd30(0x32);
    FUN_004091c0(0, 0x138, 0x3c, 0x40, 0x20, &DAT_0066d410);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1c52, &DAT_006dace0, 0xff);
    frame.ii = (int)&DAT_006dace0;
    FUN_004039a0(frame.ii, 0x1e, 0x40, 4);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x1c53, &DAT_006dace0, 0xff);
    frame.vv = (int)&DAT_006dace0;
    FUN_004039a0(frame.vv, 0x1e, 100, 0);
    LoadStringA(DAT_006f7348, 0x1c54, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_004039a0(frame.ff, 0x1e, 0x78, 0);
    LoadStringA(DAT_006f7348, 0x1c55, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_004039a0(frame.ss, 0x1e, 0x8c, 0);
    LoadStringA(DAT_006f7348, 0x79, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_004039a0(frame.cc, 0x1e, 0xa0, 0);
    LoadStringA(DAT_006f7348, 0x881, &DAT_006dace0, 0xff);
    frame.bb = (int)&DAT_006dace0;
    FUN_004039a0(frame.bb, 0x1e, 0xd2, 0);
    LoadStringA(DAT_006f7348, 0x1c56, &DAT_006dace0, 0xff);
    frame.nn = (int)&DAT_006dace0;
    FUN_004039a0(frame.nn, 0x1e, 0xe6, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0xca, &DAT_006dace0, 0xff);
    frame.mm = (int)&DAT_006dace0;
    FUN_004039a0(frame.mm, 0x1e, 0x54, 0);
    LoadStringA(DAT_006f7348, 0x1c57, &DAT_006dace0, 0xff);
    frame.aa = (int)&DAT_006dace0;
    FUN_004039a0(frame.aa, 0x1e, 0xc2, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1c58, &DAT_006dace0, 0xff);
    frame.dd = (int)&DAT_006dace0;
    FUN_004039a0(frame.dd, 0x1e, 0x108, 0);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x891, &DAT_006dace0, 0xff);
    frame.gg = (int)&DAT_006dace0;
    FUN_004039a0(frame.gg, 0x1e, 0x118, 0);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x1814, &DAT_006dace0, 0xff);
    frame.hh = (int)&DAT_006dace0;
    FUN_004039a0(frame.hh, 0x14e, 0x56, 0);
    for (; frame.local_8 < 7; frame.local_8 = frame.local_8 + 1) {
        FUN_004a5ce0(frame.local_8, 0);
    }
}
