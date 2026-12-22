// MATCH: exact
// Oracle function at virtual address 0x004f6460.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

int find_window(int param_1);
int FUN_004f6370(char *param_1);

void FUN_004f6460(void)
{
    int iVar1;
    CHAR local_cc [200];

    FUN_004f6370(local_cc);
    iVar1 = find_window(1);
    if (iVar1 != -1) {
        SetWindowTextA(*(HWND *)((int)&windows[iVar1].handle), local_cc);
    }
}
