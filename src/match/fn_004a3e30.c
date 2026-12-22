// MATCH: exact
// Oracle function at virtual address 0x004a3e30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0066d108;
extern unsigned int DAT_0067d824;

void FUN_004a3e30(void)
{
    if (DAT_0066d108 != 0) {
    }
    DAT_0066d108 = 0;
    if (DAT_0067d824 != 0) {
        KillTimer((HWND)0x0, DAT_0067d824);
    }
    DAT_0067d824 = 0;
}
