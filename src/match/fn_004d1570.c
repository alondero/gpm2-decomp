// MATCH: exact
// Oracle function at virtual address 0x004d1570.

#include "team.h"

unsigned int FUN_004d14f0(int team);

void FUN_004d1570(int team)
{
    if (FUN_004d14f0(team) != 0) {
        teams[team].engine_test_laps = 200;
    }
    else {
        teams[team].engine_test_laps = 0;
    }
}
