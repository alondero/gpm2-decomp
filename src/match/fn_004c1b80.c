// MATCH: exact
// Oracle function at virtual address 0x004c1b80.

#include "team.h"

void take_engineers_away(int team, int rank, int count)
{
    int iVar1;

    iVar1 = (rank + 1) * count * 0x14;
    teams[team].engineering.output =
        teams[team].engineering.output -
        (teams[team].line_share[1].overall * iVar1) / 100;
    teams[team].engineering.available =
        teams[team].engineering.available -
        ((100 - teams[team].line_share[1].overall) * iVar1) / 100;
    if (teams[team].engineering.output < 0) {
        teams[team].engineering.output = 0;
    }
    if (teams[team].engineering.available < 0) {
        teams[team].engineering.available = 0;
    }
}
