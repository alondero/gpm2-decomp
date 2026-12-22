// MATCH: exact
// Oracle function at virtual address 0x0043c3a0.

#include "team.h"

extern unsigned char mail_count;
extern unsigned char DAT_0069f9ad;
extern unsigned char DAT_006a7be5;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006b2e40;
extern unsigned char game_difficulty;
extern unsigned char DAT_007180f0;
int load_team_logo(void);
int FUN_00430f10(void);
int FUN_0043cad0(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_00444910(void);
int FUN_00447820(void);
int FUN_00447990(void);
int FUN_00447bd0(void);
int FUN_00447d40(void);
int FUN_004724d0(void);
int FUN_004f1b80(void);
int rand();

void FUN_0043c3a0(void)
{
    struct frame {
        int countdown;
        int row;
        int result;
        int values [11];
    } f;

    f.row = 0;
    f.values[0] = 10;
    f.values[1] = 10;
    f.values[2] = 7;
    f.values[3] = 7;
    f.values[4] = 4;
    f.values[5] = 4;
    f.values[6] = 2;
    f.values[7] = 2;
    f.values[8] = 1;
    f.values[9] = 1;
    if (teams[f.row].field_774 == 1) {
        teams[0].control = 0;
        teams[3].control = 1;
    }
    else if (teams[f.row].field_774 == 3) {
        teams[0].control = 0;
        teams[8].control = 1;
        f.result = find_driver(8, 0);
        if (f.result != 0) {
            f.result = f.result - 1;
            for (f.values[10] = 0; f.values[10] < 5; f.values[10] = f.values[10] + 1) {
                (&DAT_006adb2b)[f.values[10] + f.result * 0xae] = 4;
            }
        }
        f.result = find_driver(8, 1);
        if (f.result != 0) {
            f.result = f.result - 1;
            for (f.values[10] = 0; f.values[10] < 5; f.values[10] = f.values[10] + 1) {
                (&DAT_006adb2b)[f.values[10] + f.result * 0xae] = 4;
            }
        }
    }
    else if (teams[f.row].field_774 == 4) {
        teams[0].control = 0;
        teams[5].control = 1;
        teams[5].engine = 0;
        teams[5].engine_races_left = DAT_0069f9ad;
        teams[5].field_006 = 0x10;
        teams[5].engine_seasons = 3;
    }
    else if (teams[f.row].field_774 == 5) {
        teams[0].control = 0;
        teams[10].control = 1;
        teams[10].engine = 0;
        teams[10].engine_races_left = DAT_006a7be5;
        teams[10].field_006 = 0x10;
        teams[10].engine_seasons = 3;
    }
    FUN_00444910();
    FUN_00430f10();
    if (teams[f.row].field_774 != 0) {
        teams[f.row].difficulty = game_difficulty;
    }
    for (; f.row < 0xd; f.row = f.row + 1) {
        *(unsigned short *)(&mail_count + f.row * 2) = 0;
        if (teams[f.row].difficulty == 0) {
            teams[f.row].cash = 20000000;
        }
        else {
            teams[f.row].cash =
                f.values[teams[f.row].quality] * 1000000;
            teams[f.row].cash =
                (100 - (unsigned int)teams[f.row].difficulty * 10) *
                teams[f.row].cash;
            teams[f.row].cash =
                (unsigned int)teams[f.row].cash / 100;
        }
        teams[f.row].field_9dc = (unsigned int)teams[f.row].cash >> 2;
        teams[f.row].cash_last_race =
            teams[f.row].cash;
        teams[f.row].cash_last_season =
            teams[f.row].cash;
        teams[f.row].loan_rate = 10;
        if (teams[f.row].control == 1) {
            teams[f.row].security_adviser = 5;
            teams[f.row].field_015 = 10;
            teams[f.row].parts_supplier = 4;
        }
    }
    if (teams[0].field_774 == 1) {
        teams[0].cash = 20000000;
    }
    else if (teams[0].field_774 == 5) {
        teams[0].cash = 50000000;
    }
    else if (teams[0].field_774 == 2) {
        for (f.row = 0; f.row < 9; f.row = f.row + 1) {
            teams[0].line_progress[f.row] = 10;
        }
    }
    if (teams[0].field_774 == 1) {
        f.countdown = -1;
        do {
            f.countdown = f.countdown + 1;
        } while (*(short *)(&DAT_006b2e40 + f.countdown * 0x1a) != 0);
        teams[0].sponsor_interest[f.countdown] = 31000;
        for (f.row = 0; f.row < 0x1e; f.row = f.row + 1) {
            if (*(int *)(&DAT_007180f0 + f.row * 4) == 0) {
                teams[0].sponsor[f.row] = (unsigned char)f.countdown;
                teams[0].sponsor_value[f.row] = 1000000;
                teams[0].sponsor_races_left[f.row] = 0x11;
                teams[0].sponsor_races[f.row] = 0x11;
                teams[0].field_2c2[f.row] = 0;
            }
        }
    }
    load_team_logo();
    FUN_004f1b80();
    FUN_0043cad0();
    FUN_00447820();
    FUN_00447990();
    FUN_00447bd0();
    FUN_00447d40();
    FUN_004724d0();
    f.countdown = (rand() * 3) / 0x7fff;
    for (f.row = 0; f.row < 0x1a; f.row++) {
        if ((*(short *)(&DAT_006b2e40 + f.row * 0x1a) == 4) && (f.countdown-- == 0)) {
            for (f.countdown = 0; f.countdown < 0xe; f.countdown++) {
                if (teams[f.countdown].control == 1) {
                    teams[f.countdown].sponsor_interest[f.row] = 1;
                }
            }
            return;
        }
    }
}
