// MATCH: exact
// Oracle function at virtual address 0x00430bb0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e0f1;
extern char s__c_c__2d__3d_00716340[];
int sprintf();

void FUN_00430bb0(int param_1, int param_2)
{
    sprintf((char *)((int)chassis[param_1][param_2].part) + 0x6a, s__c_c__2d__3d_00716340,
        (int)(char)(&DAT_0069e0f0)[(unsigned int)teams[param_1].name * 0x14],
        (int)(char)(&DAT_0069e0f1)[(unsigned int)teams[param_1].name * 0x14], 0,
        chassis[param_1][param_2].season_built + 1);
}
