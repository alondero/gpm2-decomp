// MATCH: exact
// Oracle function at virtual address 0x004d15d0.

#include "team.h"

unsigned int FUN_004d14f0(int team);

void FUN_004d15d0(int team)
{
    if (FUN_004d14f0(team) != 0) {
        teams[team].chassis_test_laps = 0x15e;
    }
    else {
        teams[team].chassis_test_laps = 0;
    }
}
