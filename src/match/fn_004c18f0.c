// MATCH: exact
// Oracle function at virtual address 0x004c18f0.

#include "team.h"

void FUN_004c18f0(int team, int param_2, int param_3)
{
    int iVar1;

    iVar1 = (param_2 + 1) * param_3 * 0x14;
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
