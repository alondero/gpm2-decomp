// MATCH: exact
// Oracle function at virtual address 0x004d6120.

#include "team.h"

extern short player_team;
int finish_career(void);

void FUN_004d6120(int param_1)
{
    switch(param_1) {
    case 0:
        finish_career();
        break;
    case 1:
        teams[(int)(short)player_team].cash = 0;
        break;
    }
}
