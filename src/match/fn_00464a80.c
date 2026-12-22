// MATCH: exact
// Oracle function at virtual address 0x00464a80.

#include "team.h"

int copy_better_parts(int team, int other_team, int component)
{
    int i;
    int part_owned_2;
    int part_owned_3;

    i = 0;
    if (component >= 0x13) {
        if (teams[other_team].line_progress[component - 0x13] < teams[team].line_progress[component - 0x13]) {
            teams[other_team].line_progress[component - 0x13] = teams[team].line_progress[component - 0x13];
        }
    }
    else {
        part_owned_2 = (int)(teams[team].part_owned[component]);
        part_owned_3 = (int)(teams[other_team].part_owned[component]);
        for (; i < 0x10; i++) {
            if ((*(unsigned char *)(part_owned_3)) >= *(unsigned char *)(part_owned_2)) {
                *(char *)(part_owned_3) = *(char *)(part_owned_2);
            }
            part_owned_2++;
            part_owned_3++;
        }
    }
    return 0;
}
