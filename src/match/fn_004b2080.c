// MATCH: exact
// Oracle function at virtual address 0x004b2080.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b4780;

int FUN_004b2080(HFILE param_1)
{
    if (_lwrite(param_1, &DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90, 0x90) == -1) {
        return 0;
    }
    return 1;
}
