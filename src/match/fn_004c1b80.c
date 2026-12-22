// MATCH: exact
// Oracle function at virtual address 0x004c1b80.

#include "team.h"

void FUN_004c1b80(int param_1, int param_2, int param_3)
{
    int iVar1;

    iVar1 = (param_2 + 1) * param_3 * 0x14;
    teams[param_1].engineering.output =
        teams[param_1].engineering.output -
        (teams[param_1].line_share[1].overall * iVar1) / 100;
    teams[param_1].engineering.available =
        teams[param_1].engineering.available -
        ((100 - teams[param_1].line_share[1].overall) * iVar1) / 100;
    if (teams[param_1].engineering.output < 0) {
        teams[param_1].engineering.output = 0;
    }
    if (teams[param_1].engineering.available < 0) {
        teams[param_1].engineering.available = 0;
    }
}
