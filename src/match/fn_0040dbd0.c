// MATCH: exact
// Oracle function at virtual address 0x0040dbd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern char s_td_winp2_pcx_0071595c[];
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1, unsigned int param_2);

void FUN_0040dbd0(void)
{
    int local_8;
    int mm;
    int jj;
    int ww;

    local_8 = 0;
    FUN_00411d80(s_td_winp2_pcx_0071595c, 0x34);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        LoadStringA(DAT_006f7348, local_8 + 0x262, &DAT_006dace0, 0xff);
        mm = (int)&DAT_006dace0;
        FUN_00406de0(mm, 0x14, local_8 * 0x30 + 0x28, 0, 0xdc);
    }
    if (FUN_004112e0() != 0) {
        DAT_006dd4f8 = -0x24;
    }
    else {
        DAT_006dd4f8 = -0x24;
    }
    LoadStringA(DAT_006f7348, 0x12a3, &DAT_006dace0, 0xff);
    jj = (int)&DAT_006dace0;
    FUN_00406de0(jj, 0xfa, 0x28, 0, (int)DAT_006dd4f8);
    LoadStringA(DAT_006f7348, 0x12a4, &DAT_006dace0, 0xff);
    ww = (int)&DAT_006dace0;
    FUN_00406de0(ww, 0xfa, 0x38, 0, (int)DAT_006dd4f8);
}
