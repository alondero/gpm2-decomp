// MATCH: exact
// Oracle function at virtual address 0x0046e810.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2254;

int FUN_0046e810(int param_1, unsigned int param_2)
{
    int jj;
    int ww;
    unsigned int tt;
    int mm;
    int pp;

    pp = 0;
    ww = 0x7fff;
    for (mm = 0; mm < *(char *)((int)&DAT_0069ced4 + param_2); mm = mm + 1) {
        tt = (unsigned int)(unsigned char)(&DAT_0069f16c)[param_1 * 0xe78 + mm + param_2 * 0x10];
        jj = *(short *)(&DAT_006b2254 + (param_2 * 0x10 + tt) * 6);
        if (jj < ww) {
            ww = jj;
            pp = mm;
        }
    }
    return pp;
}
