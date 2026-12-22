// MATCH: exact
// Oracle function at virtual address 0x0040d7b0.

#include "team.h"

extern unsigned short player_team;
int load_team_logo(void);

void FUN_0040d7b0(void)
{
    int team;

    player_team = 0;
    load_team_logo();
    for (team = 0; team < 0xe; team = team + 1) {
        teams[team].difficulty = 0;
    }
}
