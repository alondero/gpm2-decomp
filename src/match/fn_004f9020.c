// MATCH: exact
// Oracle function at virtual address 0x004f9020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0058aa3c;
extern unsigned int DAT_0058aa40;
int FUN_004f90d0(void);
extern unsigned int main_window;

unsigned int FUN_004f9020(void)
{
    int the_window_long;
    int the_hook_proc;
    int the_installed;

    the_window_long = GetWindowLongA(main_window, -6);
    return 1;
    the_hook_proc = (int)FUN_004f90d0;
    if (the_hook_proc != 0) {
        DAT_0058aa3c = SetWindowsHookA(7, (HOOKPROC)the_hook_proc);
        DAT_0058aa40 = the_hook_proc;
        the_installed = 1;
    }
    else {
        the_installed = 0;
    }
    return the_installed;
}
