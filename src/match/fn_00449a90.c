// MATCH: exact
// Oracle function at virtual address 0x00449a90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411410(int param_1, int param_2);
int FUN_00446ac0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);

void FUN_00449a90(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_00411410(0x16, 0xd8, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b0f, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004039a0(iVar1, 0x22, 0x22, 4);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        FUN_00446ac0(panel_controls[local_8 + 2].left, panel_controls[local_8 + 2].top, 4,
            DAT_0069c994 == local_8, 0x1cbb, local_8, 0);
    }
}
