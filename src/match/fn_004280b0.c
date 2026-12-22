// MATCH: exact
// Oracle function at virtual address 0x004280b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_004280b0(void)
{
    int ff;
    int cc;
    int ss;
    int kk;
    kk = 200;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x19b4, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_004039a0(ff, 0x15e, kk, 0);
    kk = kk + 0x10;
    LoadStringA(DAT_006f7348, 0x19b5, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_004039a0(ss, 0x15e, kk, 0);
    kk = kk + 0x10;
    LoadStringA(DAT_006f7348, 0x19b6, &DAT_006dace0, 0xff);
    cc = (int)&DAT_006dace0;
    FUN_004039a0(cc, 0x15e, kk, 0);
}
