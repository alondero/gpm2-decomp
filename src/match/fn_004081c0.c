// MATCH: exact
// Oracle function at virtual address 0x004081c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006e86a0;

void FUN_004081c0(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        if ((&DAT_006e86a0)[local_8] != 0) {
            GlobalUnlock((HGLOBAL)(&DAT_006e86a0)[local_8]);
        }
    }
}
