// MATCH: exact
// Oracle function at virtual address 0x004d77a0.

#include "mail.h"
#include "team.h"

extern char mail_count;
extern short player_team;
int FUN_004de6b0(int param_1);

void FUN_004d77a0(void)
{
    int local_c;
    int local_8;

    for (local_c = 0; *(short *)(&mail_count + (&player_team)[0] * 2) > local_c; local_c = local_c + 1) {
        if (((mail[player_team][local_c].kind == 4) &&
            (mail[player_team][local_c].values[0] == 0)) &&
            (teams[player_team].sponsor[mail[player_team][local_c].values[2]] !=
            0xff)) {
            for (local_8 = 0; local_8 < 0x16; local_8 = local_8 + 1) {
                if (teams[player_team].sponsor[local_8] == 0xff) {
                    mail[player_team][local_c].values[2] = local_8;
                    return;
                }
            }
            mail[player_team][local_c].kind = 0xffff;
        }
    }
    FUN_004de6b0((int)player_team);
}
