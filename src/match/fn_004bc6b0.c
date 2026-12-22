// MATCH: exact
// Oracle function at virtual address 0x004bc6b0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define qsort qsort_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef qsort
#undef rand
#include "engine.h"
#include "driver.h"
#include "staff.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern int unused_15;
extern int unused_16;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char races_in_season;
extern short race_index;
extern unsigned char season_number;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006b2e40;
extern unsigned int DAT_006b7428;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char part_count;
extern short current_year;
extern unsigned char DAT_00716132;
extern unsigned char DAT_007161aa;
extern unsigned char DAT_007161d2;
extern unsigned char DAT_00716260;
extern char DAT_00716290;
extern short _DAT_00716256;
unsigned int FUN_00411200(int team, int season, unsigned int points);
unsigned int FUN_00411260(int season, unsigned int points);
unsigned int FUN_004112b0(int season, unsigned int season_points);
int FUN_004197a0(void);
int FUN_00427330(int driver, unsigned int team, unsigned int seat, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_00430cf0(void);
int FUN_00431000(void);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
int book_payment(unsigned int team, int item, int amount);
int FUN_004ab680(void);
unsigned int FUN_004bf7b0(int team, int param_2);
int FUN_004c0fd0(int team, int engine);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
unsigned char * newest_part(int team, int component);
int FUN_004c9e00(void);
int FUN_004cba90(int team, unsigned int handle, unsigned int text, char *text_2, unsigned int flags);
int FUN_004cc8c0(int team, int other_team);
int FUN_004d1de0(unsigned int target, int team);
int FUN_004e5330(int other_team);
int add_news(unsigned int story, unsigned int param_2, unsigned int param_3);
int FUN_004f1b80(void);
unsigned int compare_unsigned();
int memset();
int qsort();
int rand();

void FUN_004bc6b0(void)
{
    struct frame {
        int temp_1e8;
        char *local_string2;
        char *local_string1;
        int temp_1dc;
        int temp_1d8;
        int temp_1d4;
        int temp_1d0;
        int temp_1cc;
        int temp_1c8;
        int temp_1c4;
        int temp_1c0;
        int temp_1bc;
        int temp_1b8;
        int temp_1b4;
        int temp_1b0;
        int temp_1ac;
        int buffer [16];
        int roll;
        int local_168;
        int buffer_2 [14][3];
        unsigned int component;
        int team;
        unsigned int local_b4;
        unsigned char abStack_b0 [80];
        int other_team;
        unsigned int part;
        int local_58;
        int local_54;
        unsigned int local_50 [17];
        int driver;
        int other_driver;
    } f;

    f.local_50[0] = 0;
    f.local_50[1] = 0;
    f.local_50[2] = 1;
    f.local_50[3] = 1;
    f.local_50[4] = 2;
    f.local_50[5] = 2;
    f.local_50[6] = 3;
    f.local_50[7] = 3;
    f.local_50[8] = 4;
    f.local_50[9] = 4;
    f.local_50[10] = 5;
    f.local_50[0xb] = 6;
    f.local_50[0xc] = 6;
    f.local_50[0xd] = 7;
    f.local_50[0xe] = 8;
    f.local_50[0xf] = 9;
    for (f.local_54 = 0; f.local_54 < 0x4e; f.local_54 = f.local_54 + 1) {
        if (drivers[f.local_54].position == 0) {
            (&DAT_007161aa)[season_number] = drivers[f.local_54].id;
            (&DAT_007161d2)[season_number] =
                teams[(unsigned int)drivers[f.local_54].team].name;
            FUN_004112b0(season_number, drivers[f.local_54].season_points);
        }
        if (((f.local_54 < 0xd) && (teams[f.local_54].position == 0)) &&
            (teams[f.local_54].control != 2)) {
            (&DAT_00716132)[season_number] = teams[f.local_54].name;
            FUN_00411260(season_number, teams[f.local_54].points);
        }
    }
    for (f.team = 0; f.team < 0xe; f.team = f.team + 1) {
        if (teams[f.team].control == 1) {
            FUN_004e5330(f.team);
        }
    }
    f.local_58 = FUN_004ab680();
    if ((2 < f.local_58) && ((rand() * 2) / 0x7fff == 0)) {
        memset(f.buffer_2, 0, 0xa8);
        for (f.team = 0; f.team < 0x4e; f.team = f.team + 1) {
            if (f.buffer_2[(unsigned int)drivers[f.team].team]
                [(unsigned int)drivers[f.team].seat] == 0) {
                f.buffer_2[(unsigned int)drivers[f.team].team]
                    [(unsigned int)drivers[f.team].seat] = 1;
            }
            else {
                drivers[f.team].team = 0xe;
            }
        }
        for (f.team = 0, f.local_54 = (rand() * f.local_58) / 0x7fff; f.team < 0xd; f.team = f.team + 1) {
            if (teams[f.team].control == 2) {
                f.temp_1ac = f.local_54;
                --f.local_54;
                if (f.temp_1ac == 0) {
                    break;
                }
            }
        }
        if (f.team <= 0xd) {
            f.other_team = f.team;
            teams[f.team].control = 0;
            add_news(0x23, f.team, 0);
            FUN_004cc8c0(f.team, f.team);
            teams[f.team].contracts[4].is_signed = 0;
            teams[f.team].contracts[5].is_signed = 0;
            teams[f.team].contracts[6].is_signed = 0;
            f.local_58 = find_designer(f.team);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)designers[f.local_58].team == 14) ||
                        (teams[(char)designers[f.local_58].team].control == 2)) {
                        designers[f.local_58].team = (unsigned char)f.team;
                        break;
                    }
                }
            }
            designers[f.local_58].contract_left = 2;
            designers[f.local_58].contract_length = (unsigned int)designers[f.local_58].contract_left;
            designers[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            designers[f.local_58].morale = 2;
            designers[f.local_58].seasons_without_team = 0;
            designers[f.local_58].last_team = (unsigned char)f.team;
            teams[f.team].contracts[0].person = 0x20;
            f.local_58 = find_engineer(f.team);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)engineers[f.local_58].team == 14) ||
                        (teams[(char)engineers[f.local_58].team].control == 2)) {
                        engineers[f.local_58].team = (unsigned char)f.team;
                        break;
                    }
                }
            }
            engineers[f.local_58].contract_left = 2;
            engineers[f.local_58].contract_length = (unsigned int)engineers[f.local_58].contract_left;
            engineers[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            engineers[f.local_58].morale = 2;
            engineers[f.local_58].seasons_without_team = 0;
            engineers[f.local_58].last_team = (unsigned char)f.team;
            teams[f.team].contracts[1].person = 0x20;
            f.local_58 = find_mechanic(f.team);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)mechanics[f.local_58].team == 14) ||
                        (teams[(char)mechanics[f.local_58].team].control == 2)) {
                        mechanics[f.local_58].team = (unsigned char)f.team;
                        break;
                    }
                }
            }
            mechanics[f.local_58].contract_left = 2;
            mechanics[f.local_58].contract_length = (unsigned int)mechanics[f.local_58].contract_left;
            mechanics[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            mechanics[f.local_58].morale = 2;
            mechanics[f.local_58].seasons_without_team = 0;
            mechanics[f.local_58].last_team = (unsigned char)f.team;
            teams[f.team].contracts[2].person = 0x20;
            f.local_58 = find_commercial_manager(f.team);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)commercial_managers[f.local_58].team == 14) ||
                        (teams[(char)commercial_managers[f.local_58].team].control == 2)) {
                        commercial_managers[f.local_58].team = (unsigned char)f.team;
                        break;
                    }
                }
            }
            commercial_managers[f.local_58].contract_left = 2;
            commercial_managers[f.local_58].contract_length = (unsigned int)commercial_managers[f.local_58].contract_left;
            commercial_managers[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            commercial_managers[f.local_58].morale = 2;
            commercial_managers[f.local_58].seasons_without_team = 0;
            commercial_managers[f.local_58].last_team = (unsigned char)f.team;
            teams[f.team].contracts[3].person = 0x20;
            teams[f.other_team].total_points = 0;
            teams[f.other_team].position = 0xf;
            teams[f.other_team].last_position = 0xf;
            teams[f.other_team].successive_wins = 0;
            teams[f.other_team].position = 0;
            teams[f.other_team].points = 0;
            for (f.local_58 = 0; f.local_58 < (int)(unsigned int)season_number; f.local_58 = f.local_58 + 1) {
                teams[f.other_team].history[f.local_58].position = 0xf;
                FUN_00411200(f.other_team, f.local_58, 0);
            }
        }
    }
    for (f.other_team = 0; f.other_team < _DAT_00716256 * 2 + 2; f.other_team = f.other_team + 1) {
        f.driver = (rand() * 0x1a) / 0x7fff;
        f.team = (rand() * 0x1a) / 0x7fff;
        f.local_58 = *(short *)(&DAT_006b2e40 + f.driver * 0x1a);
        *(unsigned short *)(&DAT_006b2e40 + f.driver * 0x1a) =
            *(unsigned short *)(&DAT_006b2e40 + f.team * 0x1a);
        *(short *)(&DAT_006b2e40 + f.team * 0x1a) = f.local_58;
    }
    FUN_00431000();
    FUN_00430cf0();
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        if (teams[f.team].control == 2) {
            continue;
        }
        {
            teams[f.team].dismissals = 0;
            f.local_58 = 0;
            if (teams[f.team].position < 3) {
                f.local_58 = 1;
            }
            else if (0xc < teams[f.team].position) {
                f.local_58 = -1;
            }
            else {
                f.other_team = (rand() * 7) / 0x7fff;
                if (f.other_team == 0) {
                    f.local_58 = -1;
                }
                else if (f.other_team == 5) {
                    f.local_58 = 1;
                }
            }
            if (f.local_58 == 1) {
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)designers[find_designer(f.team)].ability)) {
                    f.temp_1b0 = find_designer(f.team);
                    --designers[f.temp_1b0].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)mechanics[find_mechanic(f.team)].ability)) {
                    f.temp_1b4 = find_mechanic(f.team);
                    --mechanics[f.temp_1b4].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)engineers[find_engineer(f.team)].ability)) {
                    f.temp_1b8 = find_engineer(f.team);
                    --engineers[f.temp_1b8].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)commercial_managers[find_commercial_manager(f.team)].ability)) {
                    f.temp_1bc = find_commercial_manager(f.team);
                    --commercial_managers[f.temp_1bc].ability;
                }
            }
            else if (f.local_58 == -1) {
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)designers[find_designer(f.team)].ability < 9)) ||
                    (0x3b < designers[find_designer(f.team)].age)) {
                    f.temp_1c0 = find_designer(f.team);
                    ++designers[f.temp_1c0].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)mechanics[find_mechanic(f.team)].ability < 9)) ||
                    (0x3b < mechanics[find_mechanic(f.team)].age)) {
                    f.temp_1c4 = find_mechanic(f.team);
                    ++mechanics[f.temp_1c4].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)engineers[find_engineer(f.team)].ability < 9)) ||
                    (0x3b < engineers[find_engineer(f.team)].age)) {
                    f.temp_1c8 = find_engineer(f.team);
                    ++engineers[f.temp_1c8].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)commercial_managers[find_commercial_manager(f.team)].ability < 9)) ||
                    (0x3b < commercial_managers[find_commercial_manager(f.team)].age)) {
                    f.temp_1cc = find_commercial_manager(f.team);
                    ++commercial_managers[f.temp_1cc].ability;
                }
            }
            if (((char)designers[find_designer(f.team)].ability < 9) &&
                (0x3b < designers[find_designer(f.team)].age)) {
                f.temp_1d0 = find_designer(f.team);
                ++designers[f.temp_1d0].ability;
            }
            if (((char)mechanics[find_mechanic(f.team)].ability < 9) &&
                (0x3b < mechanics[find_mechanic(f.team)].age)) {
                f.temp_1d4 = find_mechanic(f.team);
                ++mechanics[f.temp_1d4].ability;
            }
            if (((char)engineers[find_engineer(f.team)].ability < 9) &&
                (0x3b < engineers[find_engineer(f.team)].age)) {
                f.temp_1d8 = find_engineer(f.team);
                ++engineers[f.temp_1d8].ability;
            }
            if (((char)commercial_managers[find_commercial_manager(f.team)].ability < 9) &&
                (0x3b < commercial_managers[find_commercial_manager(f.team)].age)) {
                f.temp_1dc = find_commercial_manager(f.team);
                ++commercial_managers[f.temp_1dc].ability;
            }
            teams[f.team].quality = teams[f.team].quality * '\n';
            teams[f.team].quality = teams[f.team].quality + '\n';
            if (teams[f.team].control == 2) {
                teams[f.team].quality = teams[f.team].quality + '2';
            }
            else {
                if (teams[f.team].position < teams[f.team].last_position) {
                    teams[f.team].quality = teams[f.team].quality - 5;
                }
                else if (teams[f.team].last_position < teams[f.team].position)
                {
                    teams[f.team].quality = teams[f.team].quality + 5;
                }
                if (teams[f.team].position == 0) {
                    teams[f.team].quality = teams[f.team].quality - 5;
                }
            }
            if (teams[f.team].position == 0) {
                book_payment(f.team, 0xb, designers[find_designer(f.team)].championship_bonus);
                book_payment(f.team, 0xc, engineers[find_engineer(f.team)].championship_bonus);
                book_payment(f.team, 0xd, mechanics[find_mechanic(f.team)].championship_bonus);
                book_payment(f.team, 0xe, drivers[find_driver(f.team, 0) - 1].championship_bonus);
                book_payment(f.team, 0xe, drivers[find_driver(f.team, 1) - 1].championship_bonus);
                f.other_driver = find_driver(f.team, 2);
                if (f.other_driver != 0) {
                    book_payment(f.team, 0xe, drivers[f.other_driver - 1].championship_bonus);
                }
            }
            teams[f.team].total_points =
                (teams[f.team].total_points & 0xffff) +
                teams[f.team].points;
            teams[f.team].last_position = teams[f.team].position;
            teams[f.team].successive_wins = 0;
            teams[f.team].position = 0;
            teams[f.team].points = 0;
            f.local_58 = 0;
            for (f.component = 0; (int)f.component < 0x13; f.component = f.component + 1) {
                if (FUN_004bf7b0(f.team, f.component) == 1) {
                    f.local_58 = 1;
                }
            }
            if ((((season_number != 9) || (race_index != 0)) && (f.local_58 != 0)) &&
                (teams[f.team].control == 1)) {
                LoadStringA(app_instance, 0x1e8d, &title_buffer, 0xff);
                f.local_string1 = &title_buffer;
                LoadStringA(app_instance, 0x1e8c, &text_buffer, 0xff);
                f.local_string2 = &text_buffer;
                FUN_004cba90(f.team, main_window, f.local_string2, f.local_string1, 0);
            }
            for (f.component = 0; (int)f.component < 0x13; f.component = f.component + 1) {
                f.part = newest_part(f.team, f.component);
                for (f.other_team = 0; f.other_team < 3; f.other_team = f.other_team + 1) {
                    f.local_58 = fitted_part(f.team, f.other_team, f.component, 0, 2);
                    if ((unsigned char)(&part_count)[f.component] - 1 == f.local_58) {
                        fitted_part(f.team, f.other_team, f.component, f.part, 1);
                    }
                }
            }
            if ((season_number != 9) || (race_index != 0)) {
                if (teams[f.team].control == 1) {
                    add_event(0x22, f.team, 1, 0xffffffff);
                    if (network_mode != 0) {
                        if (network_player == 0) {
                            if (0 < f.team) {
                                FUN_004d1de0(f.team, f.team);
                            }
                        }
                    }
                }
            }
        }
    }
    FUN_004c9e00();
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        f.abStack_b0[f.team * 6] = (unsigned char)f.team;
        *(unsigned int *)((int)&f.local_b4 + f.team * 6) = (unsigned int)teams[f.team].quality;
    }
    qsort(&f.local_b4, 0xd, 6, (void *)compare_unsigned);
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        teams[(unsigned int)f.abStack_b0[f.team * 6]].quality = (char)f.local_50[f.team];
    }
    for (f.other_driver = 0; f.other_driver < 0x4e; f.other_driver = f.other_driver + 1) {
        if (((rand() << 2) / 0x7fff == 0) && ((char)drivers[f.other_driver].stamina < 4)) {
            ++drivers[f.other_driver].stamina;
        }
        if ((drivers[f.other_driver].season_points != 0) &&
            ((char)drivers[f.other_driver].quickness < 4)) {
            ++drivers[f.other_driver].quickness;
        }
        if (drivers[f.other_driver].seat == 0) {
            f.local_58 = find_driver(drivers[f.other_driver].team, 1) - 1;
            if (((f.local_58 >= 0) &&
                (((char)drivers[f.local_58].quickness + 0) < (char)drivers[f.other_driver].quickness)) &&
                ((char)drivers[f.local_58].quickness < 4)) {
                ++drivers[f.local_58].quickness;
            }
        }
        if (drivers[f.other_driver].season_races >= 0xd) {
            if ((char)drivers[f.other_driver].experience < 4) {
                ++drivers[f.other_driver].experience;
            }
            else {
                f.roll = 0;
                f.local_168 = 0;
                f.local_58 = 0;
                do {
                    f.roll = (rand() * 0xc) / 0x7fff;
                    if ((char)(&DAT_006adb2b)[f.roll + f.other_driver * 0xae] < 4) {
                        ++(&DAT_006adb2b)[f.roll + f.other_driver * 0xae];

                        f.local_168 = 1;
                    }
                    else {
                        f.temp_1e8 = f.local_58;
                        ++f.local_58;
                        if (f.temp_1e8 >= 0x14) {
                            f.local_168 = 1;
                        }
                    }
                } while (f.local_168 == 0);
            }
        }
        if ((char)drivers[f.other_driver].quickness * 2 + 0x1e <
            (int)(unsigned int)drivers[f.other_driver].age) {
            if (0 < (char)drivers[f.other_driver].quickness) {
                --drivers[f.other_driver].quickness;
            }
            else {
                f.local_50[0x10] = (unsigned int)drivers[f.other_driver].team;
                f.local_58 = find_driver(f.local_50[0x10], 2);
                if (f.local_58 != 0) {
                    f.local_58 = f.local_58 - 1;
                    f.component = (unsigned int)drivers[f.other_driver].seat;
                    drivers[f.other_driver].team = 0xe;
                    if (f.component == 0) {
                        f.driver = find_driver(f.local_50[0x10], 1) - 1;
                        drivers[f.driver].seat = 0;
                        drivers[f.local_58].seat = 1;
                    }
                    else if (f.component == 1) {
                        drivers[f.local_58].seat = 1;
                    }
                    if (teams[f.local_50[0x10]].control == 0) {
                        FUN_004197a0();
                        DAT_006b7428 = DAT_006b7428 + 0x4e;
                        FUN_00427330(0x4e, f.local_50[0x10], 2,
                            55000 - (unsigned int)teams[f.local_50[0x10]].quality * 2000,
                            (unsigned int)races_in_season, 500, 5000);
                    }
                    drivers[f.other_driver].retired = 1;
                    add_news(0x1f, f.other_driver, 0);
                }
            }
            if (0 < (char)drivers[f.other_driver].reliability) {
                --drivers[f.other_driver].reliability;
            }
            if (0 < (char)drivers[f.other_driver].wet_weather) {
                --drivers[f.other_driver].wet_weather;
            }
            if (0 < (char)drivers[f.other_driver].luck) {
                --drivers[f.other_driver].luck;
            }
            if (0 < (char)drivers[f.other_driver].stamina) {
                --drivers[f.other_driver].stamina;
            }
        }
        drivers[f.other_driver].last_position = drivers[f.other_driver].position;
        drivers[f.other_driver].season_wins = 0;
        drivers[f.other_driver].position = 0;
        drivers[f.other_driver].last_season_points =
            drivers[f.other_driver].season_points;
        drivers[f.other_driver].season_points = 0;
        ++drivers[f.other_driver].age;
        drivers[f.other_driver].season_poles = 0;
        drivers[f.other_driver].last_season_races = drivers[f.other_driver].season_races;
        drivers[f.other_driver].season_races = 0;
    }
    for (f.team = 0; f.team < 0x20; f.team = f.team + 1) {
        ++designers[f.team].age;
        ++mechanics[f.team].age;
        ++engineers[f.team].age;
        ++commercial_managers[f.team].age;
    }
    f.other_team = ((int)current_year & 3U) * 0xc;
    for (f.team = 0; f.team < (int)(unsigned int)races_in_season; f.team = f.team + 1) {
        (&DAT_00716260)[f.team] = (&DAT_00716260)[f.team] + *(char *)(f.other_team + (int)&DAT_00716290);
        f.other_team = f.other_team + 1;
    }
    if ((rand() * 10) / 0x7fff < 8) {
        FUN_004f1b80();
    }
    memset(f.buffer, 0, 0x40);
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        if (f.buffer[teams[f.team].engine] == 0) {
            ++engines[(unsigned int)teams[f.team].engine].age;

            f.buffer[teams[f.team].engine] = 1;
        }
    }
    for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
        if (teams[f.team].engine_seasons <= 0) {
            if (teams[f.team].engine_races_left < 0x10) {
                FUN_004c0fd0(f.team, teams[f.team].engine_races_left);
            }
            else if (teams[f.team].control == 0) {
                if ((rand() * 10) / 0x7fff == 0) {
                    FUN_004c0fd0(f.team, teams[f.team].quality);
                }
                else {
                    FUN_004c0fd0(f.team, teams[f.team].engine);
                }
            }
        }
    }
    for (f.team = 0; f.team < 0x20; f.team = f.team + 1) {
        if ((char)designers[f.team].team == '\r') {
            ++designers[f.team].seasons_without_team;
        }
        if ((char)engineers[f.team].team == '\r') {
            ++engineers[f.team].seasons_without_team;
        }
        if ((char)mechanics[f.team].team == '\r') {
            ++mechanics[f.team].seasons_without_team;
        }
        if ((char)commercial_managers[f.team].team == '\r') {
            ++commercial_managers[f.team].seasons_without_team;
        }
    }
    if (race_index == 0) {
        for (f.team = 0; f.team < 0xd; f.team = f.team + 1) {
            if (teams[f.team].control == 1) {
                add_news(0x22, f.team, 0);
            }
        }
    }
    ++season_number;
    ++current_year;
}
