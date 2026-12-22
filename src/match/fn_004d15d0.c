// MATCH: exact
// Oracle function at virtual address 0x004d15d0.

#include "team.h"

unsigned int team_has_test_car(int team);

void reset_chassis_test_laps(int team)
{
    if (team_has_test_car(team) != 0) {
        teams[team].chassis_test_laps = 0x15e;
    }
    else {
        teams[team].chassis_test_laps = 0;
    }
}
