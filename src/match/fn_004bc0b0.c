// MATCH: exact
// Oracle function at virtual address 0x004bc0b0.

#include "driver.h"
#include "team.h"

extern unsigned int network_player;
extern int network_players;
extern unsigned int network_mode;
extern unsigned char season_number;
extern unsigned char DAT_006adb2b;
int FUN_0042be60(void);
int FUN_00430cf0(void);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_004724d0(void);
int FUN_004bc6b0(void);
int FUN_004bedf0(void);
int FUN_004bf170(void);
int add_event(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int FUN_004cbb90(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int FUN_004d1630(void);
int rand();

void FUN_004bc0b0(void)
{
    int tt;
    int dd;
    int ww;
    int gg;
    int jj;
    int mm;
    int pp;

    for (dd = 0; dd < 0xd; dd = dd + 1) {
        if ((teams[dd].control == 1) &&
            ((((unsigned int)teams[dd].cash <= 0 || (season_number == '\n')) ||
            ((season_number == 2 && (teams[0].scenario != 0)))))) {
            teams[dd].control = 5;
        }
    }
    for (dd = 0; dd < 0x4e; dd = dd + 1) {
        if (drivers[dd].pays_to_drive == 1) {
            jj = (rand() * 3) / 0x7fff;
            switch (jj) {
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
            jj = (rand() * 3) / 0x7fff;
            switch (jj) {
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
        for (dd = 1; dd < (network_players + 0); dd = dd + 1) {
            if (teams[dd].control == 1) {
                FUN_004cbb90(0x26, dd, 1, 1, 0xffffffff);
            }
        }
    }
    FUN_004d1630();
    FUN_004bc6b0();
    FUN_00430cf0();
    FUN_0042be60();
    FUN_004bedf0();
    FUN_004724d0();
    FUN_004bf170();
    for (dd = 0; dd < 0xd; dd = dd + 1) {
        mm = find_driver(dd, pp);
        ww = (int)(char)drivers[mm].leadership;
        for (pp = 1; pp < 3; pp = pp + 1) {
            jj = find_driver(dd, pp);
            if (jj-- != 0) {
                for (gg = 0; gg < ww; gg = gg + 1) {
                    tt = (rand() * 0xc) / 0x7fff;
                    if ((char)(&DAT_006adb2b)[tt + jj * 0xae] < 4) {
                        ++(&DAT_006adb2b)[tt + jj * 0xae];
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
        for (dd = 1; dd < (network_players + 0); dd = dd + 1) {
            if (teams[dd].control == 1) {
                FUN_004cbb90(9, dd, 1, 1, 0xffffffff);
            }
        }
    }
}
