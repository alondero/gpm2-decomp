// MATCH: exact
// Oracle function at virtual address 0x004192f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006e9330;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_004192f0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_00427b70(DAT_006e8eec, DAT_006be744, DAT_006f734c, DAT_006e9330, 0x1e);
    FUN_00407de0(DAT_006e8eec, DAT_006be744, DAT_006f734c + DAT_006e8eec, DAT_006e9330 + DAT_006be744, 10,
        10, 0);
    for (; local_8 < 3; local_8 = local_8 + 1) {
        LoadStringA(DAT_006f7348, local_8 + 0x134, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_00406de0(iVar1, 8, local_8 * 0x10 + 5, 0, 0xdc);
    }
}
