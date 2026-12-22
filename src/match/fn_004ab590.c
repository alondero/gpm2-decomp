// MATCH: exact
// Oracle function at virtual address 0x004ab590.

#include "team.h"

int FUN_004ab590(int team, unsigned int control)
{
    int i;

    for (i = 0; i < 0xd; i = i + 1) {
        team = team - 1;
        if (team == -1) {
            team = 0xc;
        }
        if (teams[team].control == control) {
            return team;
        }
    }
    return -1;
}
