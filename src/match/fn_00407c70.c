// MATCH: exact
// Oracle function at virtual address 0x00407c70.

#include "team.h"

extern char DAT_007152d8[];
void draw_money();

void FUN_00407c70(int param_1)
{
    int pp;

    pp = 0x1f4;
    draw_money(DAT_007152d8, teams[param_1].cash, pp, 4, 7);
}
