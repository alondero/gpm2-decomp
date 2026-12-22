// MATCH: exact
// Oracle function at virtual address 0x004e2aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"
#include "chassis.h"

extern int unused_0;
unsigned int FUN_00457d80(int param_1);
int FUN_004d1d60(int param_1);

unsigned int FUN_004e2aa0(int param_1, int param_2)
{
    int first;
    int second;

    first = FUN_00457d80((int)chassis[param_1][param_2].tyre_pressure);
    second = FUN_004d1d60((int)session_track.tyre_pressure);
    if (second < first) {
        return 1;
    }
    if (first < second) {
        return 2;
    }
    return 0;
}
