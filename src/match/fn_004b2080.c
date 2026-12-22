// MATCH: exact
// Oracle function at virtual address 0x004b2080.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;

int FUN_004b2080(HFILE param_1)
{
    if (_lwrite(param_1, chassis[DAT_0069c994][DAT_0069c998].part, 0x90) == -1) {
        return 0;
    }
    return 1;
}
