// MATCH: exact
// Oracle function at virtual address 0x004bbff0.

#include "sponsor.h"
#include "team.h"

extern unsigned char DAT_005ca150;

void sponsor_group_for_team(int team, int *first, int *count)
{
    int local_8;

    switch(teams[team].last_position) {
    case 0:
    case 1:
    case 2:
        local_8 = 0;
        break;
    case 3:
    case 4:
    case 5:
        local_8 = 1;
        break;
    case 6:
    case 7:
    case 8:
        local_8 = 2;
        break;
    default:
        local_8 = 3;
        break;
    }
    *first = local_8;
    *count = wealth_groups[4].last - *(int *)(&DAT_005ca150 + *first * 8);
}
