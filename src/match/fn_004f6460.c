// MATCH: exact
// Oracle function at virtual address 0x004f6460.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058abcc;
int FUN_004f58c0(int param_1);
int FUN_004f6370(char *param_1);

void FUN_004f6460(void)
{
    int iVar1;
    CHAR local_cc [200];

    FUN_004f6370(local_cc);
    iVar1 = FUN_004f58c0(1);
    if (iVar1 != -1) {
        SetWindowTextA(*(HWND *)((int)&DAT_0058abcc + iVar1 * 0x555a), local_cc);
    }
}
