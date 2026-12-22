// MATCH: exact
// Oracle function at virtual address 0x00407cc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

int FUN_00407cc0(int team, int param_2)
{
    int i;
    unsigned int result;

    for (i = 0, result = 100; i < 0x1a; i = i + 1) {
        result = result - (unsigned int)teams[team].field_100[i][param_2];
    }
    return result;
}
