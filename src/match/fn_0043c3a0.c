// MATCH: exact
// Oracle function at virtual address 0x0043c3a0.

#include "sponsor.h"
#include "team.h"

extern int unused_0;
extern unsigned char mail_count;
extern unsigned char DAT_006adb2b;
extern unsigned char game_difficulty;
extern unsigned char zone_class;
int load_team_logo(void);
int reset_sponsors(void);
int set_up_player_teams(void);
int find_driver(unsigned int team, unsigned int seat);
int move_players_first(void);
int set_computer_tyres(void);
int set_computer_fuel(void);
int set_computer_spares(void);
int set_computer_security(void);
int reset_insurance(void);
int share_out_fuel_suppliers(void);
int rand();

void set_up_new_game(void)
{
    int the_values[11];
    int the_result;
    int the_row;
    int the_countdown;

    the_row = 0;
    the_values[0] = 10;
    the_values[1] = 10;
    the_values[2] = 7;
    the_values[3] = 7;
    the_values[4] = 4;
    the_values[5] = 4;
    the_values[6] = 2;
    the_values[7] = 2;
    the_values[8] = 1;
    the_values[9] = 1;
    if (teams[the_row].scenario == 1) {
        teams[0].control = 0;
        teams[3].control = 1;
    }
    else if (teams[the_row].scenario == 3) {
        teams[0].control = 0;
        teams[8].control = 1;
        the_result = find_driver(8, 0);
        if (the_result != 0) {
            the_result = the_result - 1;
            for (the_values[10] = 0; the_values[10] < 5; the_values[10] = the_values[10] + 1) {
                (&DAT_006adb2b)[the_values[10] + the_result * 0xae] = 4;
            }
        }
        the_result = find_driver(8, 1);
        if (the_result != 0) {
            the_result = the_result - 1;
            for (the_values[10] = 0; the_values[10] < 5; the_values[10] = the_values[10] + 1) {
                (&DAT_006adb2b)[the_values[10] + the_result * 0xae] = 4;
            }
        }
    }
    else if (teams[the_row].scenario == 4) {
        teams[0].control = 0;
        teams[5].control = 1;
        teams[5].engine = 0;
        teams[5].engine_races_left = teams[1].engine;
        teams[5].field_006 = 0x10;
        teams[5].engine_seasons = 3;
    }
    else if (teams[the_row].scenario == 5) {
        teams[0].control = 0;
        teams[10].control = 1;
        teams[10].engine = 0;
        teams[10].engine_races_left = teams[10].engine;
        teams[10].field_006 = 0x10;
        teams[10].engine_seasons = 3;
    }
    move_players_first();
    reset_sponsors();
    if (teams[the_row].scenario != 0) {
        teams[the_row].difficulty = game_difficulty;
    }
    for (; the_row < 0xd; the_row = the_row + 1) {
        *(unsigned short *)(&mail_count + the_row * 2) = 0;
        if (teams[the_row].difficulty == 0) {
            teams[the_row].cash = 20000000;
        }
        else {
            teams[the_row].cash =
                the_values[teams[the_row].quality] * 1000000;
            teams[the_row].cash =
                (100 - (unsigned int)teams[the_row].difficulty * 10) *
                teams[the_row].cash;
            teams[the_row].cash =
                (unsigned int)teams[the_row].cash / 100;
        }
        teams[the_row].quarter_opening_cash = (unsigned int)teams[the_row].cash >> 2;
        teams[the_row].cash_last_race =
            teams[the_row].cash;
        teams[the_row].cash_last_season =
            teams[the_row].cash;
        teams[the_row].loan_rate = 10;
        if (teams[the_row].control == 1) {
            teams[the_row].security_adviser = 5;
            teams[the_row].parts_renewal = 10;
            teams[the_row].parts_supplier = 4;
        }
    }
    if (teams[0].scenario == 1) {
        teams[0].cash = 20000000;
    }
    else if (teams[0].scenario == 5) {
        teams[0].cash = 50000000;
    }
    else if (teams[0].scenario == 2) {
        for (the_row = 0; the_row < 9; the_row = the_row + 1) {
            teams[0].line_progress[the_row] = 10;
        }
    }
    if (teams[0].scenario == 1) {
        the_countdown = -1;
        do {
            the_countdown = the_countdown + 1;
        } while (sponsors[the_countdown].wealth != 0);
        teams[0].sponsor_interest[the_countdown] = 31000;
        for (the_row = 0; the_row < 0x1e; the_row = the_row + 1) {
            if (*(int *)(&zone_class + the_row * 4) == 0) {
                teams[0].sponsor[the_row] = (unsigned char)the_countdown;
                teams[0].sponsor_value[the_row] = 1000000;
                teams[0].sponsor_races_left[the_row] = 0x11;
                teams[0].sponsor_races[the_row] = 0x11;
                teams[0].sponsor_is_one_off[the_row] = 0;
            }
        }
    }
    load_team_logo();
    share_out_fuel_suppliers();
    set_up_player_teams();
    set_computer_tyres();
    set_computer_fuel();
    set_computer_spares();
    set_computer_security();
    reset_insurance();
    the_countdown = (rand() * 3) / 0x7fff;
    for (the_row = 0; the_row < 0x1a; the_row++) {
        if ((sponsors[the_row].wealth == 4) && (the_countdown-- == 0)) {
            for (the_countdown = 0; the_countdown < 0xe; the_countdown++) {
                if (teams[the_countdown].control == 1) {
                    teams[the_countdown].sponsor_interest[the_row] = 1;
                }
            }
            return;
        }
    }
}
