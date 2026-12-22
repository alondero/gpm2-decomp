// MATCH: exact
// Oracle function at virtual address 0x00430bb0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern unsigned char team_names;
extern unsigned char DAT_0069e0f1;
extern char s__c_c__2d__3d_00716340[];
int sprintf();

void FUN_00430bb0(int team, int seat)
{
    sprintf((char *)((int)chassis[team][seat].part) + 0x6a, s__c_c__2d__3d_00716340,
        (int)(char)(&team_names)[(unsigned int)teams[team].name * 0x14],
        (int)(char)(&DAT_0069e0f1)[(unsigned int)teams[team].name * 0x14], 0,
        chassis[team][seat].season_built + 1);
}
