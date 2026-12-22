// MATCH: exact
// Oracle function at virtual address 0x004f56e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;

void FUN_004f56e0(int param_1)
{
    if (((param_1 >= 0) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0)) &&
        (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
        ShowWindow(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a), 0);
    }
}
