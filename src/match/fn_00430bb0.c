// MATCH: exact
// Oracle function at virtual address 0x00430bb0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char DAT_0069e0f1;
int sprintf();

void name_chassis(int team, int seat)
{
    sprintf((char *)((int)chassis[team][seat].part) + 0x6a, "%c%c%.2d%.3d",
        (int)(char)(&team_names)[(unsigned int)teams[team].name * 0x14],
        (int)(char)(&DAT_0069e0f1)[(unsigned int)teams[team].name * 0x14], 0,
        chassis[team][seat].season_built + 1);
}
