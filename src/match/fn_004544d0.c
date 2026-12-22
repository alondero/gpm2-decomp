// MATCH: exact
// Oracle function at virtual address 0x004544d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_0040bd30(char param_1);
int FUN_00454370(int param_1);
int FUN_00454760(int param_1, int param_2);
int FUN_00454f30(int param_1);
int FUN_004654a0(void);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);

void FUN_004544d0(void)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int unused;
        int row;
        int base;
    } frame;

    frame.unused = 0x1e240;
    frame.base = -0x91;
    FUN_0040bd30(0xc);
    FUN_004654a0();
    DAT_006dd4f8 = 0xdc;
    if (DAT_00645d02 == 6) {
        for (frame.row = 0; frame.row < 9; frame.row = frame.row + 1) {
            FUN_00409670(frame.row * 2 + 1, *(unsigned int *)(&DAT_00692f74 + (frame.row + 5) * 0x40),
                *(unsigned int *)(&DAT_00692f78 + (frame.row + 5) * 0x40), 0x3c, 0x2c, DAT_006e8ed0,
                0x700);
        }
    }
    for (frame.row = 0; frame.row < 0xb; frame.row = frame.row + 1) {
        FUN_00454f30(frame.row);
    }
    FUN_00454760(0xffffffff, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x19f0, &DAT_006dace0, 0xff);
    frame.ii = (int)&DAT_006dace0;
    FUN_004039a0(frame.ii, 0xf, 0x60, 0);
    LoadStringA(DAT_006f7348, 0x19f1, &DAT_006dace0, 0xff);
    frame.vv = (int)&DAT_006dace0;
    FUN_00403d00(frame.vv, 0x5a, frame.base + 0xf0, 0);
    LoadStringA(DAT_006f7348, 0x19f2, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_00403d00(frame.ff, 0x5a, frame.base + 0x12a, 0);
    LoadStringA(DAT_006f7348, 0x19f3, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_00403d00(frame.ss, 0x5a, frame.base + 0x14a, 0);
    LoadStringA(DAT_006f7348, 0x19f4, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_004039a0(frame.cc, 0xf, frame.base + 0x102, 0);
    LoadStringA(DAT_006f7348, 0x19f5, &DAT_006dace0, 0xff);
    frame.cccc = (int)&DAT_006dace0;
    FUN_004039a0(frame.cccc, 0xf, frame.base + 0x110, 0);
    FUN_004091c0(0, 0x34, 0x6f, 5, 0x2c, DAT_006e8ed0 + 0xe2e0);
    FUN_00476150(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (DAT_00645d02 != 6) {
        FUN_00454370(0);
    }
}
