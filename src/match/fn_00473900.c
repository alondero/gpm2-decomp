// MATCH: exact
// Oracle function at virtual address 0x00473900.

#include "team.h"

extern char DAT_0069f4e0;
extern char DAT_0069f4e4;
extern char DAT_0069f4f0;
extern char DAT_0069f4f4;
extern char DAT_0069f4f8;
extern char DAT_0069f4fc;
extern char DAT_0069f500;
extern unsigned char DAT_0069f510;
extern short player_team;

void FUN_00473900(char param_1)
{
    int local_c;
    int local_8;

    if (param_1 == 0) {
        *(int *)(&DAT_0069f500 + player_team * 0xe78) =
            *(int *)((int)&DAT_0069f500 + player_team * 0xe78) +
            *(int *)((int)&DAT_0069f4e4 + player_team * 0xe78);
        *(unsigned int *)(&DAT_0069f4f0 + player_team * 0xe78) = 0;
        local_8 = *(int *)(&DAT_0069f500 + player_team * 0xe78);
        for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
            *(int *)(&DAT_0069f4f0 + player_team * 0xe78) =
                *(int *)(&DAT_0069f4f0 + player_team * 0xe78) +
                (int)((unsigned int)(unsigned char)(&DAT_0069f510)[player_team * 0xe78] * local_8) / 0x640;
            local_8 = local_8 - local_8 / 0x20;
        }
        *(int *)(&DAT_0069f4f4 + player_team * 0xe78) =
            *(int *)(&DAT_0069f4f0 + player_team * 0xe78) +
            *(int *)(&DAT_0069f4e0 + player_team * 0xe78);
        *(unsigned int *)(&DAT_0069f4fc + player_team * 0xe78) =
            (int)((unsigned int)(unsigned char)(&DAT_0069f510)[player_team * 0xe78] *
            *(int *)(&DAT_0069f500 + player_team * 0xe78)) / 0x640 +
            (*(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) >> 5);
        if (*(unsigned int *)(&DAT_0069f4f8 + player_team * 0xe78) > 0) {
            (&DAT_0069f510)[player_team * 0xe78] = (&DAT_0069f510)[player_team * 0xe78] + 5;
        }
        *(unsigned int *)(&DAT_0069f4f8 + player_team * 0xe78) = 0x20;
    }
    else {
        *(int *)(&DAT_0069f500 + player_team * 0xe78) =
            *(int *)((int)&DAT_0069f500 + player_team * 0xe78) -
            teams[player_team].loan_repay;
        teams[player_team].loan_interest = 0;
        local_8 = teams[player_team].loan_remaining;
        if (teams[player_team].loan_remaining == 0) {
            teams[player_team].loan_rate = 10;
            teams[player_team].loan_races_left = 0;
            teams[player_team].loan = 0;
        }
        for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
            teams[player_team].loan_interest =
                teams[player_team].loan_interest +
                (int)((unsigned int)teams[player_team].loan_rate * local_8) / 0x640;
            local_8 = local_8 - local_8 / 0x20;
        }
        teams[player_team].field_9c4 =
            teams[player_team].loan_interest +
            teams[player_team].loan;
        teams[player_team].loan_instalment =
            (int)((unsigned int)teams[player_team].loan_rate *
            teams[player_team].loan_remaining) / 0x640 +
            ((unsigned int)teams[player_team].loan >> 5);
    }
}
