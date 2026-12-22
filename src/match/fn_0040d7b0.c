// MATCH: exact
// Oracle function at virtual address 0x0040d7b0.

#include "team.h"

extern unsigned short DAT_006dc7e0;
int FUN_0040d760(void);

void FUN_0040d7b0(void)
{
    int local_8;

    DAT_006dc7e0 = 0;
    FUN_0040d760();
    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        teams[local_8].difficulty = 0;
    }
}
