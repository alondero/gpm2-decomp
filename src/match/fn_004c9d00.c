// MATCH: exact
// Oracle function at virtual address 0x004c9d00.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "team.h"

extern int unused_0;
extern int unused_1;
int compare_second_number(int param_1, int param_2);
int qsort();

int order_computer_teams(unsigned char *teams_2)
{
    unsigned int the_team;
    unsigned int local_70 [26];
    size_t local_8;

    for (the_team = 0, local_8 = 0; (int)the_team < 0xd; the_team = the_team + 1) {
        if (teams[the_team].control == 0) {
            local_70[local_8 * 2] = the_team;
            local_70[local_8 * 2 + 1] = (unsigned int)teams[the_team].last_position;
            local_8 = local_8 + 1;
        }
    }
    qsort(local_70, local_8, 8, compare_second_number);
    for (the_team = 0; (int)the_team < (int)local_8; the_team = the_team + 1) {
        *teams_2 = (char)local_70[the_team * 2];
        teams_2 = teams_2 + 1;
    }
    return local_8 - 1;
}
