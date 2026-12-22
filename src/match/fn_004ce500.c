// MATCH: exact
// Oracle function at virtual address 0x004ce500.

#include "team.h"

extern int network_players;
extern int network_mode;
extern char DAT_005c9564;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char DAT_0069f976;
extern unsigned char season_number;
extern int FUN_004ce7e0();
extern int FUN_004cf360();
extern int FUN_004d20a0();
extern int FUN_004e59b0();

void FUN_004ce500(void)
{
    int local_4;

    if (network_mode != 0) {
        for (local_4 = 0; (network_players + 0) > local_4; local_4++) {
            teams[local_4].total_points = teams[local_4].total_points + teams[local_4].points;
            teams[local_4].points = 0;
        }
        FUN_004d20a0();
    }
    else {
        page_choice_2 = FUN_004cf360();
        teams[page_choice_2].total_points = teams[page_choice_2].total_points + teams[page_choice_2].points;
        teams[page_choice_2].points = 0;
        FUN_004e59b0(0, 0, 0);
        DAT_005c9564 = 1;
        if (season_number == 0xa) {
            page_choice_3 = 0x19;
        }
        else {
            if (season_number == 3 && teams[0].field_774 != 0) {
                page_choice_3 = 0x17;
                DAT_005c9564 = 1;
                switch (teams[0].field_774) {
                case 1:
                    if (teams[0].wins >= 3) {
                        page_choice_3 = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                case 2:
                case 4:
                    if (teams[0].championships >= 1) {
                        page_choice_3 = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                case 3:
                    if (teams[0].wins >= 1) {
                        page_choice_3 = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                case 5:
                    if (teams[0].championships >= 1 && DAT_0069f976 >= 1) {
                        page_choice_3 = 0x16;
                        DAT_005c9564 = 0;
                    }
                    break;
                }
            }
            else {
                if ((unsigned int)teams[page_choice_2].cash <= 0) {
                    page_choice_3 = 0x18;
                    DAT_005c9564 = 0;
                }
            }
        }
        FUN_004ce7e0();
    }
}
