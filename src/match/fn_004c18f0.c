// MATCH: exact
// Oracle function at virtual address 0x004c18f0.

#include "team.h"

void take_designers_away(int team, int rank, int count)
{
    int iVar1;

    iVar1 = (rank + 1) * count * 0x14;
    teams[team].design.output =
        teams[team].design.output -
        (teams[team].line_share[0].overall * iVar1) / 100;
    teams[team].design.available =
        teams[team].design.available -
        ((100 - teams[team].line_share[0].overall) * iVar1) / 100;
    if (teams[team].design.output < 0) {
        teams[team].design.output = 0;
    }
    if (teams[team].design.available < 0) {
        teams[team].design.available = 0;
    }
}
