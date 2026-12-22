// MATCH: exact
// Oracle function at virtual address 0x00440620.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c998;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411340(int param_1);
int FUN_00440850(int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00440620(void)
{
    int local_20[8];

    FUN_00411340(0);
    if (DAT_0069c998 != 5) {
        FUN_0044ad40(2, 2, 1);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x11e9, &DAT_006dace0, 0xff);
    local_20[5] = (int)&DAT_006dace0;
    FUN_004039a0(local_20[5], 0x24, (((DAT_0069c998 == 5) ? -1 : 0) & 0x23) + 0x172, 0);
    if (DAT_0069c998 == 5) {
        local_20[7] = 0x10;
    }
    else {
        local_20[7] = 0xd;
    }
    for (local_20[6] = 0; local_20[6] < local_20[7] + 0; local_20[6] = local_20[6] + 1) {
        FUN_00440850(local_20[6], 0);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x11ea, &DAT_006dace0, 0xff);
    local_20[4] = (int)&DAT_006dace0;
    FUN_004039a0(local_20[4], 0x24, DAT_006be744 + 0x16, 0);
    if (DAT_0069c998 == 5) {
        LoadStringA(DAT_006f7348, 0x11eb, &DAT_006dace0, 0xff);
        local_20[3] = (int)&DAT_006dace0;
        FUN_004039a0(local_20[3], DAT_006e8eec + 200, DAT_006be744 + 0x16, 0);
        LoadStringA(DAT_006f7348, 0x11ed, &DAT_006dace0, 0xff);
        local_20[2] = (int)&DAT_006dace0;
        FUN_004039a0(local_20[2], 0x1a9, DAT_006be744 + 0x16, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x11ec, &DAT_006dace0, 0xff);
        local_20[1] = (int)&DAT_006dace0;
        FUN_004039a0(local_20[1], DAT_006e8eec + 200, DAT_006be744 + 0x16, 0);
        LoadStringA(DAT_006f7348, 0x11ed, &DAT_006dace0, 0xff);
        local_20[0] = (int)&DAT_006dace0;
        FUN_004039a0(local_20[0], 0x145, DAT_006be744 + 0x16, 0);
    }
}
