// MATCH: exact
// Oracle function at virtual address 0x004c1620.

#include "team.h"

void take_mechanics_away(int team, int rank, int count)
{
    int iVar1;

    iVar1 = (rank + 1) * count * 0x14;
    teams[team].mechanics.output =
        teams[team].mechanics.output -
        (teams[team].line_share[2].overall * iVar1) / 100;
    teams[team].mechanics.available =
        teams[team].mechanics.available -
        ((100 - teams[team].line_share[2].overall) * iVar1) / 100;
    if (teams[team].mechanics.output < 0) {
        teams[team].mechanics.output = 0;
    }
    if (teams[team].mechanics.available < 0) {
        teams[team].mechanics.available = 0;
    }
}
