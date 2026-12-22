// MATCH: exact
// Oracle function at virtual address 0x0043f4c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);

void FUN_0043f4c0(void)
{
    int local_8;
    char *pcVar1;
    char *pcVar2;

    local_8 = 0;
    FUN_00411340(0);
    LoadStringA(DAT_006f7348, 0x11b3, &DAT_006dace0, 0xff);
    pcVar1 = &DAT_006dace0;
    FUN_00406de0(pcVar1, 0x14, 0x23, 0, 0xdc);
    DAT_006dd4f8 = 0xdc;
    for (; local_8 < 7; local_8 = local_8 + 1) {
        LoadStringA(DAT_006f7348, local_8 + 0x3ae7, &DAT_006dace0, 0xff);
        pcVar2 = &DAT_006dace0;
        FUN_004039a0(pcVar2, DAT_006e8eec + 0x14, local_8 * 0x19 + DAT_006be744 + 0x3c, 0);
    }
}
