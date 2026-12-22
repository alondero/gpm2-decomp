// MATCH: exact
// Oracle function at virtual address 0x004bc0b0.

#include "driver.h"
#include "team.h"

extern int unused_0;
extern unsigned int network_player;
extern int network_players;
extern unsigned int network_mode;
extern unsigned char season_number;
extern unsigned char DAT_006adb2b;
int roll_new_driver_ratings(void);
int clear_team_season(void);
int find_driver(unsigned int team, unsigned int seat);
int reset_insurance(void);
int start_season(void);
int renew_computer_teams(void);
int give_computer_teams_sponsors(void);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
int send_event(unsigned char type, unsigned char team, unsigned char value);
int roll_haggles(void);
int rand();

void start_new_season(void)
{
    int roll;
    int dd;
    int leadership_9;
    int a;
    int driver_2;
    int driver_a;
    int other_seat;

    for (dd = 0; dd < 0xd; dd = dd + 1) {
        if ((teams[dd].control == 1) &&
            ((((unsigned int)teams[dd].cash <= 0 || (season_number == '\n')) ||
            ((season_number == 2 && (teams[0].scenario != 0)))))) {
            teams[dd].control = 5;
        }
    }
    for (dd = 0; dd < 0x4e; dd = dd + 1) {
        if (drivers[dd].pays_to_drive == 1) {
            driver_2 = (rand() * 3) / 0x7fff;
            switch (driver_2) {
            case 1:
                if (500000 < drivers[dd].asking_price) {
                    drivers[dd].asking_price =
                        drivers[dd].asking_price - 500000;
                }
                break;
            case 2:
                if (drivers[dd].asking_price < 3500000) {
                    drivers[dd].asking_price =
                        drivers[dd].asking_price + 500000;
                }
                break;
            }
        }
    }
    for (dd = 0; dd < 0x4e; dd = dd + 1) {
        if (drivers[dd].pays_to_drive == 1) {
            driver_2 = (rand() * 3) / 0x7fff;
            switch (driver_2) {
            case 1:
                if (500000 < drivers[dd].asking_price) {
                    drivers[dd].asking_price =
                        drivers[dd].asking_price - 500000;
                }
                break;
            case 2:
                if (drivers[dd].asking_price < 3500000) {
                    drivers[dd].asking_price =
                        drivers[dd].asking_price + 5000000;
                }
                break;
            }
        }
    }
    add_event(0x26, 0, 1, 1, 0xffffffff);
    if ((network_mode != 0) && (network_player == 0)) {
        for (dd = 1; dd < network_players; dd = dd + 1) {
            if (teams[dd].control == 1) {
                send_event(0x26, dd, 1, 1, 0xffffffff);
            }
        }
    }
    roll_haggles();
    start_season();
    clear_team_season();
    roll_new_driver_ratings();
    renew_computer_teams();
    reset_insurance();
    give_computer_teams_sponsors();
    for (dd = 0; dd < 0xd; dd = dd + 1) {
        driver_a = find_driver(dd, other_seat);
        leadership_9 = (int)(char)drivers[driver_a].leadership;
        for (other_seat = 1; other_seat < 3; other_seat = other_seat + 1) {
            driver_2 = find_driver(dd, other_seat);
            if (driver_2-- != 0) {
                for (a = 0; a < leadership_9; a = a + 1) {
                    roll = (rand() * 0xc) / 0x7fff;
                    if ((char)(&DAT_006adb2b)[roll + driver_2 * 0xae] < 4) {
                        ++(&DAT_006adb2b)[roll + driver_2 * 0xae];
                    }
                }
            }
        }
    }
    for (dd = 0; dd < 0xd; dd = dd + 1) {
        if ((teams[dd].control == 1) &&
            (teams[dd].facility_state[5] == 2)) {
            teams[dd].chassis_test_laps =
                teams[dd].chassis_test_laps + 100;
            teams[dd].engine_test_laps =
                teams[dd].engine_test_laps + 0x3c;
        }
    }
    add_event(9, 0, 1, 1, 0xffffffff);
    if ((network_mode != 0) && (network_player == 0)) {
        for (dd = 1; dd < network_players; dd = dd + 1) {
            if (teams[dd].control == 1) {
                send_event(9, dd, 1, 1, 0xffffffff);
            }
        }
    }
}
