// MATCH: exact
// Oracle function at virtual address 0x0047cad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069ee10;
extern char DAT_0069ee24;
extern char DAT_0069ee74;
extern char DAT_0069ee88;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00718698;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_0047cad0(int param_1)
{
    struct {
        int tt;
        int ww;
        int gg;
        int jj;
        unsigned int mm;
        int pp;
    } s;

    s.pp = 0;
    for (s.gg = 0; s.gg < 0x14; s.gg = s.gg + 1) {
        if ((unsigned char)(&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + s.gg] < 0x1a) {
            s.mm = (unsigned int)DAT_0069cf0c - (int)DAT_0069eb24;
            if ((int)(unsigned int)(unsigned char)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + s.gg] > (int)s.mm) {
            }
            else {
                s.mm = (unsigned int)(unsigned char)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + s.gg];
            }
            s.pp = ((unsigned int *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78))[s.gg] /
                (unsigned int)(unsigned char)(&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + s.gg] * s.mm + s.pp;
        }
    }
    if (param_1 != 0) {
        FUN_0049d850(0x14, 0x19a, 0x15e, 0x20);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x18cf, &DAT_006dace0, 0xff);
    s.ww = (int)&DAT_006dace0;
    s.jj = FUN_004039a0(s.ww, 0x14, 0x19a, 0);
    DAT_006dd4f8 = 0xb;
    s.jj = FUN_004a61e0(&DAT_00718698, s.pp, s.jj + 4, 0x19a, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x18d0, &DAT_006dace0, 0xff);
    s.tt = (int)&DAT_006dace0;
    FUN_004039a0(s.tt, 0x14, 0x1aa, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x14, 0x19a, 0x15e, 0x20);
    }
}
