// MATCH: exact
// Oracle function at virtual address 0x00407c70.

#include "team.h"

extern char DAT_007152d8[];
void draw_money();

void draw_cash(int team)
{
    int x;

    x = 0x1f4;
    draw_money(DAT_007152d8, teams[team].cash, x, 4, 7);
}
