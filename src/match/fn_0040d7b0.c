// MATCH: exact
// Oracle function at virtual address 0x0040d7b0.

#include "team.h"

extern unsigned short player_team;
int load_team_logo(void);

void FUN_0040d7b0(void)
{
    int local_8;

    player_team = 0;
    load_team_logo();
    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        teams[local_8].difficulty = 0;
    }
}
