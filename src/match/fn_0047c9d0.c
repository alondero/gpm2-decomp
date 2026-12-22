// MATCH: exact
// Oracle function at virtual address 0x0047c9d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_0047c8c0(int param_1);
int FUN_0047cad0(int param_1);
int FUN_0047ccf0(int param_1, int param_2, int param_3);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0047c9d0(void)
{
    int local_c;
    int ff;
    int cc;
    int ss;
    int dd;

    local_c = 0;
    dd = 0;
    FUN_0040bd30(0x33);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b29, &DAT_006e8a00, 0xff);
    ff = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x3b3c, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_004e4810(ss, ff, 0x14, 0x34);
    LoadStringA(DAT_006f7348, 0x3b2b, &DAT_006dace0, 0xff);
    cc = (int)&DAT_006dace0;
    FUN_004039a0(cc, 0xfa, 0xed, 4);
    FUN_0047c8c0(0);
    for (; local_c < 0x14; local_c = local_c + 1) {
        FUN_0047ccf0(local_c, 0, 0);
    }
    FUN_0047cad0(0);
}
