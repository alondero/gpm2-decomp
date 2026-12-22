// MATCH: exact
// Oracle function at virtual address 0x004f9020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0058aa3c;
extern unsigned int DAT_0058aa40;
int FUN_004f90d0(void);
extern unsigned int DAT_006e932c;

unsigned int FUN_004f9020(void)
{
    struct {
        int hook_proc;
        int installed;
        int window_long;
    } f;

    f.window_long = GetWindowLongA(DAT_006e932c, -6);
    return 1;
    f.hook_proc = (int)FUN_004f90d0;
    if (f.hook_proc != 0) {
        DAT_0058aa3c = SetWindowsHookA(7, (HOOKPROC)f.hook_proc);
        DAT_0058aa40 = f.hook_proc;
        f.installed = 1;
    }
    else {
        f.installed = 0;
    }
    return f.installed;
}
