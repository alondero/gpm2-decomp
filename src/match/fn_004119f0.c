// MATCH: exact
// Oracle function at virtual address 0x004119f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_007153f4;
extern unsigned int DAT_007153f8;

void FUN_004119f0(void)
{
    if (DAT_007153f4 != 0) {
    }
    DAT_007153f4 = 0;
    if ((DAT_007153f8 != 0) && (KillTimer((HWND)0x0, DAT_007153f8) != 0)) {
        DAT_007153f8 = 0;
    }
}
