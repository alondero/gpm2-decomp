// MATCH: exact
// Oracle function at virtual address 0x004d0140.

#include "chassis.h"

extern unsigned char season_number;
extern short player_team;
int FUN_004c3df0(void);
int FUN_004d0300(void);
int FUN_00507e90(void);

void FUN_004d0140(void)
{
    int local_c;
    int local_8;

    local_c = -1;
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
        if ((chassis[player_team][local_8].season_built <
            (short)(unsigned short)season_number) ||
            (chassis[player_team][local_8].field_88 == 0)) {
            local_c = local_8;
        }
    }
    FUN_00507e90();
    if (local_c != -1) {
        FUN_004d0300();
    }
    else {
        FUN_004c3df0();
    }
}
