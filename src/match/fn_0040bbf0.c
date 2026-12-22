// MATCH: exact
// Oracle function at virtual address 0x0040bbf0.

#include "team.h"

extern short player_team;
int FUN_0040d760(void);

void FUN_0040bbf0(void)
{
    int found;

    found = 0;
    do {
        ++player_team;
        if ((int)(short)player_team == 0xd) {
            player_team = 0;
        }
        if ((unsigned int)teams[(int)(short)player_team].control == 1) {
            found = 1;
        }
    } while (found == 0);
    FUN_0040d760();
}
