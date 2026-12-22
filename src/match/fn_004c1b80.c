// MATCH: exact
// Oracle function at virtual address 0x004c1b80.

#include "team.h"

void FUN_004c1b80(int team, int param_2, int param_3)
{
    int iVar1;

    iVar1 = (param_2 + 1) * param_3 * 0x14;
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
