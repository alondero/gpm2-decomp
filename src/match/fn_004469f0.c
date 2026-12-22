// MATCH: exact
// Oracle function at virtual address 0x004469f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411340(int param_1);
int FUN_00446ac0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_00446d90(int param_1);

void FUN_004469f0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_00411340(0);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        FUN_00446ac0(DAT_006e8eec + 0x14, local_8 * 0x23 + DAT_006be744 + 0x37, 3, DAT_0069c994 == local_8,
            1, local_8, 0);
    }
    FUN_00446d90(0);
    LoadStringA(DAT_006f7348, 0x1267, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, DAT_006e8eec + 0x14, DAT_006be744 + 0x14, 0);
}
