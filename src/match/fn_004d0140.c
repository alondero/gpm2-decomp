// MATCH: exact
// Oracle function at virtual address 0x004d0140.

#include "chassis.h"

extern unsigned char season_number;
extern short player_team;
int next_event(void);
int show_buy_parts_page(void);
int close_notice(void);

void FUN_004d0140(void)
{
    int local_c;
    int local_8;

    local_c = -1;
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
        if ((chassis[player_team][local_8].season_built <
            (short)(unsigned short)season_number) ||
            (chassis[player_team][local_8].engine_fitted == 0)) {
            local_c = local_8;
        }
    }
    close_notice();
    if (local_c != -1) {
        show_buy_parts_page();
    }
    else {
        next_event();
    }
}
