// MATCH: exact
// Oracle function at virtual address 0x004c1620.

#include "team.h"

void FUN_004c1620(int param_1, int param_2, int param_3)
{
    int iVar1;

    iVar1 = (param_2 + 1) * param_3 * 0x14;
    teams[param_1].mechanics.output =
        teams[param_1].mechanics.output -
        (teams[param_1].line_share[2].overall * iVar1) / 100;
    teams[param_1].mechanics.available =
        teams[param_1].mechanics.available -
        ((100 - teams[param_1].line_share[2].overall) * iVar1) / 100;
    if (teams[param_1].mechanics.output < 0) {
        teams[param_1].mechanics.output = 0;
    }
    if (teams[param_1].mechanics.available < 0) {
        teams[param_1].mechanics.available = 0;
    }
}
