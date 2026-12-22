// MATCH: exact
// Oracle function at virtual address 0x004f5610.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0058abc0;
extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern int DAT_00695f00;
extern char DAT_006e8ef0;
int FUN_00481250(void);

void FUN_004f5610(int param_1)
{
    if ((((param_1 >= 0) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0)) &&
        (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) &&
        ((*(int *)(&DAT_0058abc0 + param_1 * 0x555a) != 1 ||
        ((DAT_006e8ef0 == 11 && (DAT_00695f00 == FUN_00481250)))))) {
        ShowWindow(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a), 5);
    }
}
