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

int chassis_cost(int team, int seat)
{
    int result;

    result = (unsigned int)season_number * 10000 + 250000;
    if ((seat < 3) && (*(short *)(&DAT_006b47fa + team * 0x1b0 + seat * 0x90) == -1)) {
        result = result + engines[(unsigned int)teams[team].engine].price;
    }
    return result;
}
