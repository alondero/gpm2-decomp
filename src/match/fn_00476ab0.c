// MATCH: exact
// Oracle function at virtual address 0x00476ab0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char DAT_0069ee9e;
extern unsigned char DAT_0069eea0;

int FUN_00476ab0(int param_1, int param_2)
{
    int local_c;
    int local_8;

    local_8 = 100;
    for (local_c = 0; local_c < teams[param_1].line_share[param_2].active_lines;
        local_c = local_c + 1) {
        local_8 = local_8 - teams[param_1].line_share[param_2].line[local_c];
    }
    return local_8;
}
