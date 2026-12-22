// MATCH: exact
// Oracle function at virtual address 0x004deaa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069cf0c;
extern unsigned short DAT_0069cf0e;
extern short DAT_0069eb24;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004deaa0(void)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int local_8;
    } s;

    s.local_8 = -1;
    if (DAT_0069cf0c == 0x10) {
        FUN_0040bd30(0x2a);
    }
    else {
        FUN_0040bd30(0x52);
    }
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x102c, &DAT_006e8a00, 0xff);
    s.ii = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x3b3a, &DAT_006dace0, 0xff);
    s.vv = (int)&DAT_006dace0;
    FUN_004e4810(s.vv, s.ii, 0x2d, 0x38);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x102d, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    FUN_004039a0(s.ff, 0x46, s.local_8 * 0x14 + 0x6e, 0);
    LoadStringA(DAT_006f7348, 0x102e, &DAT_006dace0, 0xff);
    s.ss = (int)&DAT_006dace0;
    FUN_004039a0(s.ss, 0xd7, s.local_8 * 0x14 + 0x6e, 0);
    LoadStringA(DAT_006f7348, 0x102f, &DAT_006dace0, 0xff);
    s.cc = (int)&DAT_006dace0;
    FUN_004039a0(s.cc, 0x15e, s.local_8 * 0x14 + 0x6e, 0);
    DAT_006dd4f8 = 0xb;
    for (s.local_8 = 0; s.local_8 < (int)(unsigned int)DAT_0069cf0c; s.local_8 = s.local_8 + 1) {
        FUN_004039a0(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[s.local_8] * 0x94, 0x46, s.local_8 * 0x14 + 0x6e, 0
            );
        if ((DAT_0069eb24 + 0) > s.local_8) {
            FUN_004039a0(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[s.local_8] * 0x94 + 0x32, 0xd7, s.local_8 * 0x14 + 0x6e, 0);
            FUN_004039a0(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[s.local_8] * 0x94 + 0x46, 0x15e, s.local_8 * 0x14 + 0x6e, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x1030, &DAT_006dace0, 0xff);
            s.cccc = (int)&DAT_006dace0;
            FUN_004039a0(s.cccc, 0xd7, s.local_8 * 0x14 + 0x6e, 0);
        }
    }
}
