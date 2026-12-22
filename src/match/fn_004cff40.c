// MATCH: exact
// Oracle function at virtual address 0x004cff40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern unsigned char season_number;
extern unsigned char DAT_006b47fa;

int FUN_004cff40(int param_1, int param_2)
{
    int local_8;

    local_8 = (unsigned int)season_number * 10000 + 250000;
    if ((param_2 < 3) && (*(short *)(&DAT_006b47fa + param_1 * 0x1b0 + param_2 * 0x90) == -1)) {
        local_8 = local_8 + engines[(unsigned int)teams[param_1].engine].price;
    }
    return local_8;
}
