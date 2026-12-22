// MATCH: exact
// Oracle function at virtual address 0x00464a80.

#include "team.h"

extern int unused_0;
extern char DAT_0069f03d[];

int copy_better_parts(int team, int other_team, int component)
{
    int i;
    int part_owned_2;
    int part_owned_3;

    i = 0;
    if (component >= 0x13) {
        if (((unsigned char (*)[3704])(DAT_0069f03d + component))[other_team][0] < ((unsigned char (*)[3704])(DAT_0069f03d + component))[team][0]) {
            ((char (*)[3704])(DAT_0069f03d + component))[other_team][0] = ((char (*)[3704])(DAT_0069f03d + component))[team][0];
        }
    }
    else {
        part_owned_2 = (int)(teams[team].part_owned[component]);
        part_owned_3 = (int)(teams[other_team].part_owned[component]);
        for (; i < 0x10; i++) {
            if ((*(unsigned char *)(part_owned_3) + 0) >= *(unsigned char *)(part_owned_2)) {
                *(char *)(part_owned_3) = *(char *)(part_owned_2);
            }
            part_owned_2++;
            part_owned_3++;
        }
    }
    return 0;
}
