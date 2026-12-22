// MATCH: exact
// Oracle function at virtual address 0x004290b0.

#include "driver.h"

extern unsigned char DAT_00690a10;
extern unsigned char races_in_season;
extern short race_index;
int atoi();

unsigned int FUN_004290b0(int param_1)
{
    int local_c;
    unsigned int iVar1;

    local_c = atoi(&DAT_00690a10 + 0x64);
    if (param_1 >= 0) {
        iVar1 = (unsigned int)drivers[param_1].contract_races_left;
    }
    else {
        iVar1 = 0;
    }
    if ((int)((&races_in_season)[0] + 1) < (int)((int)race_index + iVar1)) {
        return 1;
    }
    if ((int)((unsigned int)races_in_season + (unsigned int)races_in_season) < (int)(race_index + local_c + iVar1)) {
        return 0;
    }
    return 1;
value_done:
    ;
}
