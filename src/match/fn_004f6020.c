// MATCH: exact
// Oracle function at virtual address 0x004f6020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00713d40;
int FUN_004f5e30(int param_1);
int FUN_004f60b0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned char param_6);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);

void FUN_004f6020(int param_1)
{
    int iVar1;
    RECT local_18;
    int local_8;

    local_8 = FUN_004f5e30(param_1);
    iVar1 = 1;
    if (local_8 != -1) {
        GetClientRect(DAT_00713d40, &local_18);
        if (FUN_004f86d0(0) == -1) {
            iVar1 = 0;
        }
        FUN_004f60b0(local_8, local_18.left, local_18.top, local_18.right - local_18.left,
            local_18.bottom - local_18.top, 2);
        if (iVar1 != 0) {
            FUN_004f8830();
        }
    }
}
