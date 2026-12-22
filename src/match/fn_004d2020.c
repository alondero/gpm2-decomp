// MATCH: exact
// Oracle function at virtual address 0x004d2020.

#include "team.h"

extern int DAT_005c9570[][0x1a];

void FUN_004d2020(void)
{
    int j;
    int i;

    for (j = 0; j < 0x13; j++) {
        for (i = 0; i < 0x10; i++) {
            if (teams[0].part_owned[j][i] != DAT_005c9570[j][i]) {
            }
        }
    }
}
