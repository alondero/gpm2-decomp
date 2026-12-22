// MATCH: exact
// Oracle function at virtual address 0x004081c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006e86a0;

void unlock_buffers(void)
{
    int i;

    for (i = 0; i < 0xe; i = i + 1) {
        if ((&DAT_006e86a0)[i] != 0) {
            GlobalUnlock((HGLOBAL)(&DAT_006e86a0)[i]);
        }
    }
}
