// MATCH: exact
// Oracle function at virtual address 0x004f9020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0058aa3c;
extern unsigned int DAT_0058aa40;
int debug_mouse_hook(void);
extern unsigned int main_window;

unsigned int hook_debug_mouse(void)
{
    int the_window_long;
    int the_hook_proc;
    int the_installed;

    the_window_long = GetWindowLongA(main_window, -6);
    return 1;
    the_hook_proc = (int)debug_mouse_hook;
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
