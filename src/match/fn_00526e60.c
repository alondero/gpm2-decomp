// MATCH: exact
// Oracle function at virtual address 0x00526e60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d00;
extern char DAT_0069f621;
extern char DAT_0069f622;
extern char DAT_0069f623;
int FUN_004a1f20(int param_1, int param_2);
int FUN_00507f90(unsigned int param_1);
int FUN_00508fc0(unsigned int param_1, void *param_2, size_t param_3, int param_4);
int FUN_0050bb50(unsigned int param_1, int param_2);

void FUN_00526e60(void)
{
    unsigned char dd [44];
    unsigned char *tt;
    int gg;
    int ww;
    int jj;
    int mm;
    int pp;

    mm = (int)DAT_00645d00;
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    }
    else {
        for (ww = 0; ww < 0xd; ww = ww + 1) {
            pp = 2;
            for (jj = 0; jj < 3; jj = jj + 1) {
                pp = FUN_0050bb50(ww, pp);
                if (pp == 2) {
                    gg = -1;
                }
                else {
                    DAT_00645d00 = -1;
                    gg = FUN_004a1f20(pp, ww);
                    if ((jj != 0) && ((char)(&DAT_0069f621)[ww * 0xe78] == gg)) {
                        gg = -1;
                    }
                }
                (&DAT_0069f621)[ww * 0xe78 + jj] = (unsigned char)gg;
            }
        }
        if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
            tt = dd;
            for (ww = 0; ww < 0xe; ww = ww + 1) {
                *tt = (&DAT_0069f621)[ww * 0xe78];
                tt = tt + 1;
                *tt = (&DAT_0069f622)[ww * 0xe78];
                tt = tt + 1;
                *tt = (&DAT_0069f623)[ww * 0xe78];
                tt = tt + 1;
            }
            FUN_00508fc0(0x3b, dd, 0x2a, 0);
            FUN_00507f90(0x5dc);
        }
        DAT_00645d00 = (short)mm;
    }
}
