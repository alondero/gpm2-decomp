// MATCH: exact
// Oracle function at virtual address 0x004c5be0.

#include "result.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern char DAT_00511610[];
extern unsigned char DAT_005ca000;
extern char DAT_005ca0a0[];
extern char DAT_005ca0b0[];
extern unsigned char DAT_005caf40;
extern unsigned char pole_driver;
extern int DAT_00638ba8;
extern char car_incident[];
extern char DAT_00661110[];
extern char DAT_0066dc40[];
extern char DAT_0066dc42[];
extern char DAT_0066dc44[];
extern char DAT_0066dc46[];
extern char DAT_0066dc48[];
extern char DAT_0066dc4a[];
extern char DAT_0066dc4c[];
extern short DAT_0066dc50;
extern short DAT_0066dc5e;
extern char DAT_0069cbb0[];
extern char DAT_0069cbb2[];
extern char DAT_0069cbb4[];
extern char DAT_0069cbb6[];
extern char DAT_0069cbb8[];
extern char DAT_0069cbba[];
extern char DAT_0069cbbc[];
extern char DAT_0069cbbe[];
extern short finisher_count;
extern unsigned char races_in_season;
extern char season_tracks[];
extern char team_names[];
extern short race_index;
extern unsigned char DAT_006ac4cc;
extern unsigned char DAT_006ac4cd;
extern char DAT_006adb6d[];
extern char DAT_006b1ca2[];
extern char DAT_006b1cb2[];
extern char points_for_place[];
extern short DAT_006b37f8;
extern short points_for_pole;
extern short player_team;
extern int driver_name();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int book_payment();
extern int FUN_004c3230();
extern int send_mail();
extern int FUN_004e59b0();
extern int FUN_004e5ae0();
extern int FUN_004e9b20();
extern int FUN_005115b0();
extern int memset();
extern int qsort();
extern int rand();
extern int strcpy();

// Below the declarations, because above them it would change the operand order.
extern int unused_0;
extern int unused_1;
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "staff.h"
#include "team.h"
#include "track.h"

void FUN_004c5be0(void)
{
    char local_84_d[4];
    char local_80_d[16];
    int local_70_d;
    int local_6c_c;
    int local_68_d;
    int local_64_d;
    int local_60_e;
    int local_5c_c;
    int local_58_d;
    int local_54_e;
    int local_4c_b;
    int local_40_c;
    int local_14_b;
    int local_50_e;
    int local_48;
    int local_44_d;
    int local_3c_a;
    int local_38_c;
    int local_34_c;
    int local_30_c;
    int local_2c_a;
    char local_28_c[16];
    char local_18_c;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_44_d = 0;
    local_10_f = race_index;
    local_3c_a = 0;
    race_index = DAT_005caf40;
    local_18_c = (char)DAT_005ca000;
    current_track = *(struct track *)DAT_005ca0b0;
    memset((int)local_28_c, 0, 0xe);
    for (local_14_b = 0; local_14_b < 0x4e; local_14_b++) {
        drivers[local_14_b].latest_position = 0xff;
        drivers[local_14_b].race_points[race_index] = 0;
        drivers[local_14_b].result[race_index] = 0xff;
    }
    for (local_40_c = 0; local_40_c < 0x27; local_40_c++) {
        race_results[local_40_c].team = 0xffff;
    }
    local_38_c = finisher_count;
    for (local_40_c = 0; (local_40_c + 0) < local_38_c; local_40_c++) {
        local_3c_a++;
        local_50_e = race_finishers[local_40_c].car;
        local_14_b = cars[local_50_e].driver;
        race_results[local_40_c].driver = race_finishers[local_40_c].driver;
        race_results[local_40_c].team = race_finishers[local_40_c].team;
        race_results[local_40_c].laps = race_finishers[local_40_c].laps;
        race_results[local_40_c].hours = race_finishers[local_40_c].hours;
        race_results[local_40_c].minutes = race_finishers[local_40_c].minutes;
        race_results[local_40_c].seconds = race_finishers[local_40_c].seconds;
        race_results[local_40_c].fraction = race_finishers[local_40_c].fraction;
        *(char *)(DAT_00661110 + local_40_c) = *(char *)(car_incident + local_50_e);
        drivers[local_14_b].latest_position = *(char *)(local_50_e * 0x606 + DAT_00638ba8 + 0xc);
        drivers[local_14_b].latest_points = 0;
        (drivers[local_14_b].races)++;
        (drivers[local_14_b].season_races)++;
        drivers[local_14_b].result[race_index] = (char)local_40_c;
        if (cars[local_50_e].lap < 0) {
            drivers[local_14_b].result[race_index] = 0xff;
        }
        *(char *)(local_28_c + cars[local_40_c].team) = 1;
    }
    local_4_l = *(short *)DAT_0066dc4c + ((*(short *)DAT_0066dc46 * 0x3c + *(short *)DAT_0066dc48) * 0x3c + *(short *)DAT_0066dc4a) * 0x3e8;
    local_c_g = (unsigned short)current_track.pole_fraction + (current_track.pole_minutes * 0x3c + current_track.pole_seconds) * 0x3e8;
    for (local_50_e = 1; local_3c_a > local_50_e; local_50_e++) {
        if (race_results[local_50_e].laps == current_track.laps) {
            local_34_c = race_results[local_50_e].fraction + ((race_results[local_50_e].hours * 0x3c + race_results[local_50_e].minutes) * 0x3c + race_results[local_50_e].seconds) * 0x3e8;
            if (local_34_c - local_4_l > local_c_g) {
                local_30_c = (local_34_c - local_4_l) / local_c_g;
                race_results[local_50_e].laps = race_results[local_50_e].laps - local_30_c;
            }
        }
    }
    strcpy((int)(current_track.last_winner), driver_name(*(short *)DAT_0066dc40));
    strcpy((int)(current_track.last_winning_team), (int)(team_names + teams[*(short *)DAT_0066dc42].name * 0x14));
    (drivers[*(short *)DAT_0066dc40].season_wins)++;
    tracks[DAT_005ca000] = current_track;
    for (local_40_c = 0; (unsigned int)local_40_c < 0x14; local_40_c++) {
        if (race_results[local_40_c].team != -1) {
            local_14_b = race_results[local_40_c].driver;
            drivers[local_14_b].race_points[race_index] = *(char *)(points_for_place + local_40_c * 2);
            if (*(short *)(points_for_place + local_40_c * 2) != 0) {
                (drivers[local_14_b].points_finishes)++;
                drivers[local_14_b].season_points = ((&drivers[local_14_b].season_points)[0] + 0) + *(short *)(points_for_place + local_40_c * 2);
                drivers[local_14_b].points = ((&drivers[local_14_b].points)[0] + 0) + *(short *)(points_for_place + local_40_c * 2);
                if (local_40_c < 0xd && (local_50_e = race_results[local_40_c].team) != -1) {
                    teams[local_50_e].points = teams[local_50_e].points + *(short *)(points_for_place + local_40_c * 2);
                    for (local_4c_b = 0; local_4c_b < 0x1a; local_4c_b++) {
                        if (teams[local_50_e].field_100[local_4c_b][0] != 0) {
                            teams[local_50_e].sponsor_interest[local_4c_b] = teams[local_50_e].sponsor_interest[local_4c_b] + *(short *)(points_for_place + local_40_c * 2) * 0xa;
                        }
                    }
                }
            }
            drivers[local_14_b].latest_points = *(char *)(points_for_place + local_40_c * 2);
            book_payment(drivers[local_14_b].team, 8, *(short *)(points_for_place + local_40_c * 2) * 0x2710);
        }
    }
    book_payment(drivers[pole_driver].team, 8, 0x2710);
    drivers[pole_driver].season_points = drivers[pole_driver].season_points + points_for_pole;
    drivers[local_14_b].race_points[race_index] = drivers[local_14_b].race_points[race_index] + points_for_pole;
    drivers[local_14_b].latest_points = drivers[local_14_b].latest_points + points_for_pole;
    drivers[local_14_b].points = drivers[local_14_b].points + points_for_pole;
    teams[drivers[pole_driver].team].points = teams[drivers[pole_driver].team].points + points_for_pole;
    for (local_44_d = 0; local_44_d < 0xd; local_44_d++) {
        if (teams[local_44_d].control == 1) {
            for (local_40_c = 0; local_40_c < 0xd; local_40_c++) {
                if (race_results[local_40_c].team == local_44_d) {
                    if (teams[local_44_d].quality < 3 && (teams[local_44_d].quality + 1) * 2 < local_40_c) {
                        local_2c_a = (rand() << 2) / 0x7fff;
                        switch (local_2c_a) {
                        case 0:
                            local_2c_a = find_designer(local_44_d);
                            if (designers[local_2c_a].morale != 0) {
                                (designers[local_2c_a].morale)--;
                            }
                            break;
                        case 1:
                            local_2c_a = find_engineer(local_44_d);
                            if (engineers[local_2c_a].morale != 0) {
                                (engineers[local_2c_a].morale)--;
                            }
                            break;
                        case 2:
                            local_2c_a = find_mechanic(local_44_d);
                            if (mechanics[local_2c_a].morale != 0) {
                                (mechanics[local_2c_a].morale)--;
                            }
                            break;
                        case 3:
                            local_2c_a = find_commercial_manager(local_44_d);
                            if (commercial_managers[local_2c_a].morale != 0) {
                                (commercial_managers[local_2c_a].morale)--;
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    for (local_40_c = 0; local_40_c < 0xd; local_40_c++) {
        if (*(short *)DAT_0066dc42 == local_40_c) {
            (teams[local_40_c].successive_wins)++;
            (teams[local_40_c].wins)++;
            local_14_b = *(short *)DAT_0066dc40;
            (drivers[local_14_b].wins)++;
            local_2c_a = find_designer(local_44_d);
            if (designers[local_2c_a].morale < 4) {
                (designers[local_2c_a].morale)++;
            }
            local_2c_a = find_engineer(local_44_d);
            if (engineers[local_2c_a].morale < 4) {
                (engineers[local_2c_a].morale)++;
            }
            local_2c_a = find_mechanic(local_44_d);
            if (mechanics[local_2c_a].morale < 4) {
                (mechanics[local_2c_a].morale)++;
            }
            local_2c_a = find_commercial_manager(local_44_d);
            if (commercial_managers[local_2c_a].morale < 4) {
                (commercial_managers[local_2c_a].morale)++;
            }
            book_payment(local_40_c, 0xb, designers[find_designer(local_40_c)].race_bonus);
            book_payment(local_40_c, 0xc, engineers[find_engineer(local_40_c)].race_bonus);
            book_payment(local_40_c, 0xd, mechanics[find_mechanic(local_40_c)].race_bonus);
            book_payment(local_40_c, 0xe, drivers[local_14_b].race_bonus);
        }
        else {
            teams[local_40_c].successive_wins = 0;
        }
    }
    (teams[*(short *)DAT_0066dc42].season_wins)++;
    if (race_results[1].team != -1) {
        (teams[race_results[1].team].season_seconds)++;
    }
    if (race_results[2].team != -1) {
        (teams[race_results[2].team].season_thirds)++;
    }
    local_58_d = 0x270f;
    local_60_e = 0x270f;
    local_54_e = 0x270f;
    local_5c_c = -1;
    for (local_40_c = 0; local_40_c < 0x27; local_40_c++) {
        if (FUN_004c3230(0, cars[local_40_c].best_minutes, cars[local_40_c].best_seconds, cars[local_40_c].best_fraction, 0, local_58_d, local_60_e, local_54_e) != 0) {
            local_5c_c = cars[local_40_c].driver;
            local_58_d = cars[local_40_c].best_minutes;
            local_60_e = cars[local_40_c].best_seconds;
            local_54_e = cars[local_40_c].best_fraction;
        }
    }
    if (local_5c_c == -1 || local_58_d == 0x270f) {
        local_5c_c = (rand() << 2) / 0x7fff;
        local_5c_c = race_finishers[local_5c_c].car;
        if (cars[local_5c_c].status < 8) {
            local_5c_c = pole_driver;
        }
        else {
            local_5c_c = cars[local_5c_c].driver;
        }
        strcpy((int)(current_track.lap_record_driver), driver_name(local_5c_c));
        current_track.lap_record_minutes = current_track.fastest_lap_minutes;
        current_track.lap_record_seconds = current_track.fastest_lap_seconds;
        current_track.lap_record_fraction = current_track.fastest_lap_fraction;
    }
    drivers[local_5c_c].season_points = drivers[local_5c_c].season_points + DAT_006b37f8;
    teams[drivers[local_5c_c].team].points = teams[drivers[local_5c_c].team].points + DAT_006b37f8;
    (drivers[local_5c_c].fastest_laps)++;
    ((char (*)[174])DAT_006adb6d)[local_5c_c][race_index] = ((unsigned char (*)[174])DAT_006adb6d)[local_5c_c][race_index] + DAT_006b37f8;
    if (local_5c_c >= 0) {
        book_payment(drivers[local_5c_c].team, 8, 0x1388);
    }
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].race_ledger[8] != 0) {
            send_mail(player_team, 0, 0xb, teams[player_team].race_ledger[8], DAT_005ca000, -1);
        }
    }
    for (player_team = 0; player_team < 0xd; player_team++) {
        for (local_2c_a = 0; local_2c_a < 7; local_2c_a++) {
            if (local_2c_a != 5) {
                teams[player_team].training_result[local_2c_a] = 0;
            }
        }
    }
    FUN_004e9b20();
    for (local_40_c = 0; local_40_c < 0x4e; local_40_c++) {
        if (local_40_c < 0xd && teams[local_40_c].control != 2) {
            if (teams[local_40_c].position == 0 && (race_index == 6 || race_index == 9 || race_index == 0xe)) {
                FUN_004e59b0(7, local_40_c, 0);
            }
            if ((race_index == 4 || race_index == 7 || race_index == 0xc) && teams[local_40_c].control == 1 && teams[local_40_c].last_position + 2 < teams[local_40_c].position) {
                FUN_004e59b0(0xe, local_40_c, 0);
            }
            if ((race_index == 7 || race_index == 8 || race_index == 0xd) && teams[local_40_c].control == 1 && teams[local_40_c].points > 0 && teams[local_40_c].last_position - 2 > teams[local_40_c].position) {
                FUN_004e59b0(0xf, local_40_c, 0);
            }
            if (*(short *)DAT_0066dc42 == local_40_c && race_results[1].team == local_40_c) {
                FUN_004e59b0(0x13, local_40_c, 0);
            }
        }
        if (pole_driver == local_40_c) {
            if (drivers[local_40_c].result[race_index] == 0) {
                FUN_004e59b0(0x12, local_40_c, 0);
            }
            else {
                if (drivers[local_40_c].latest_points == 0) {
                    FUN_004e59b0(0x11, local_40_c, rand() * 0xa / 0x7fff);
                }
            }
        }
        if (drivers[local_40_c].result[race_index] == 1 && drivers[local_40_c].wins == 0) {
            FUN_004e59b0(0x30, local_40_c, rand() * 0xa / 0x7fff);
        }
        if (teams[drivers[local_40_c].team].control == 1 && drivers[local_40_c].seat == 1 && drivers[local_40_c].season_points == 0 && (race_index == 6 || race_index == 0xa || race_index == 0xc)) {
            FUN_004e59b0(2, local_40_c, rand() * 0x14 / 0x7fff);
        }
        if (teams[drivers[local_40_c].team].control == 1 && drivers[local_40_c].seat == 0 && drivers[local_40_c].season_points == 0 && (race_index == 0xa || race_index == 0xe)) {
            FUN_004e59b0(0x31, local_40_c, rand() * 0x14 / 0x7fff);
        }
        if (teams[drivers[local_40_c].team].control == 1 && drivers[local_40_c].latest_points == drivers[local_40_c].points && drivers[local_40_c].latest_points != 0) {
            FUN_004e59b0(0x32, local_40_c, rand() * 0x14 / 0x7fff);
        }
        else {
            if (teams[drivers[local_40_c].team].control == 1 && drivers[local_40_c].latest_points == drivers[local_40_c].season_points && drivers[local_40_c].latest_points != 0 && race_index >= 3) {
                FUN_004e59b0(3, local_40_c, rand() * 0x14 / 0x7fff);
            }
        }
        if (drivers[local_40_c].result[race_index] == 0 && drivers[local_40_c].wins == 1) {
            FUN_004e59b0(4, local_40_c, rand() * 0x14 / 0x7fff);
        }
        else {
            if ((race_index > 2 || (local_40_c < 0xe && teams[drivers[local_40_c].team].control == 1)) && drivers[local_40_c].result[race_index] == 0 && drivers[local_40_c].season_wins == 1) {
                FUN_004e59b0(0x33, local_40_c, rand() * 0x14 / 0x7fff);
            }
        }
        if (race_index >= 3 && drivers[local_40_c].result[(unsigned int)race_index - 2] == 0 && drivers[local_40_c].result[(unsigned int)race_index - 1] == 0 && drivers[local_40_c].result[race_index] == 0) {
            local_64_d = race_index;
            local_68_d = 0;
            while (local_64_d >= 0 && drivers[local_40_c].result[local_64_d] == 0) {
                local_64_d--;
                local_68_d++;
            }
            FUN_004e59b0(6, local_40_c, local_68_d);
        }
        if (races_in_season - 1 == race_index && drivers[local_40_c].position == 0 && teams[drivers[local_40_c].team].control != 2 && drivers[local_40_c].seat < 2) {
            (drivers[local_40_c].championships)++;
            (teams[drivers[local_40_c].team].field_e46)++;
            if (drivers[local_40_c].championships == 1) {
                FUN_004e59b0(0xa, local_40_c, 0);
            }
            else {
                FUN_004e59b0(9, local_40_c, 0);
            }
        }
        if ((char)drivers[local_40_c].absence_races != 0) {
            local_2c_a = drivers[local_40_c].team;
            if (*(unsigned char *)(DAT_005ca0a0 + local_2c_a) != 0) {
                send_mail(local_2c_a, 0, 0xa, local_40_c, 0, -1);
            }
            else {
                if ((teams[drivers[local_40_c].team].insurance_policy[drivers[local_40_c].seat] & 2) != 0) {
                    local_8 = (unsigned int)drivers[local_40_c].salary / drivers[local_40_c].contract_races;
                    send_mail(local_2c_a, 0, 0xa, local_40_c, local_8, -1);
                    book_payment(local_2c_a, 7, local_8);
                }
                else {
                    if ((teams[drivers[local_40_c].team].insurance_policy[drivers[local_40_c].seat] & 4) != 0 && drivers[local_40_c].absence_cause == 0x64 && (char)drivers[local_40_c].absence_races == 0x64) {
                        drivers[local_40_c].absence_races = 0x63;
                        local_8 = (unsigned int)drivers[local_40_c].salary / drivers[local_40_c].contract_races * drivers[local_40_c].contract_races_left;
                        send_mail(local_2c_a, 0, 0xa, local_40_c, local_8, -1);
                        book_payment(local_2c_a, 7, local_8);
                    }
                }
            }
            if (drivers[local_40_c].absence_cause != 0x64 && --((char)drivers[local_40_c].absence_races) <= 0) {
                drivers[local_40_c].absence_cause = 0;
                local_44_d = drivers[local_40_c].team;
                if (teams[local_44_d].control == 0 && local_44_d < 0xe) {
                    for (local_70_d = 0; local_70_d < 3; local_70_d++) {
                        local_14_b = find_driver(local_44_d, local_70_d);
                        if (local_14_b != 0) {
                            local_6c_c = 0xa - (char)drivers[local_14_b - 1].quickness;
                        }
                        else {
                            local_6c_c = 0;
                        }
                        *(char *)(local_80_d + local_70_d * 6) = (char)local_14_b;
                        *(int *)(local_84_d + local_70_d * 6) = local_6c_c;
                    }
                    qsort((int)local_84_d, 3, 6, (int)DAT_00511610);
                    for (local_70_d = 0; local_70_d < 3; local_70_d++) {
                        if (*(int *)(local_84_d + local_70_d * 6) != 0) {
                            drivers[*(unsigned char *)(local_80_d + local_70_d * 6) - 1].seat = (char)local_70_d;
                        }
                    }
                }
            }
        }
        if ((char)drivers[local_40_c].latest_position == 0) {
            drivers[local_40_c].morale = 4;
        }
        else {
            if ((char)drivers[local_40_c].latest_position == 1) {
                drivers[local_40_c].morale = (char)drivers[local_40_c].morale + 2;
            }
            else {
                if ((char)drivers[local_40_c].latest_position == 2) {
                    (drivers[local_40_c].morale)++;
                }
                else {
                    if (drivers[local_40_c].latest_points != 0) {
                        (drivers[local_40_c].morale)++;
                    }
                    else {
                        if (drivers[local_40_c].latest_points != 0 && drivers[local_40_c].latest_points == drivers[local_40_c].season_points) {
                            drivers[local_40_c].morale = 4;
                        }
                        else {
                            for (local_2c_a = 0; local_2c_a < 0x1e; local_2c_a++) {
                                if (*(short *)(DAT_006b1ca2 + local_2c_a * 0x1a) == local_40_c) {
                                    switch (*(short *)(DAT_006b1cb2 + local_2c_a * 0x1a)) {
                                    case 1:
                                        if (drivers[local_40_c].result[race_index] == 0xff) {
                                            (drivers[local_40_c].morale)--;
                                        }
                                        break;
                                    case 0:
                                        break;
                                    case 2:
                                        drivers[local_40_c].morale = (char)drivers[local_40_c].morale - 2;
                                        break;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((char)drivers[local_40_c].morale < 0 || (char)drivers[local_40_c].morale > 0x80) {
            drivers[local_40_c].morale = 0;
        }
        if ((char)drivers[local_40_c].morale > 4) {
            drivers[local_40_c].morale = 4;
        }
    }
    for (local_40_c = 0; local_40_c < 0x4e; local_40_c++) {
        if (drivers[local_40_c].pays_to_drive != 0 && drivers[local_40_c].team < 0xe && drivers[local_40_c].result[race_index] != 0xff) {
            book_payment(drivers[local_40_c].team, 0x1e, (unsigned int)drivers[local_40_c].salary / races_in_season);
        }
    }
    for (local_40_c = 0; local_40_c < 0xd; local_40_c++) {
        if (*(unsigned char *)(local_28_c + local_40_c) != 0) {
            (teams[local_40_c].races)++;
            if (teams[local_40_c].control == 0) {
                for (local_48 = 0; local_48 < 3; local_48++) {
                    for (local_4c_b = 0; local_4c_b < 0x13; local_4c_b++) {
                        if (FUN_005115b0(local_40_c, local_48, local_4c_b) != 0) {
                            chassis[local_40_c][local_48].condition[local_4c_b] = rand() * 0xa / 0x7fff + 0x4b;
                        }
                    }
                }
            }
        }
    }
    race_index = local_10_f;
    current_track = tracks[*(short *)(season_tracks + race_index * 2)];
    for (local_44_d = 0; local_44_d < 0xe; local_44_d++) {
        if (teams[local_44_d].control != 2 && (local_2c_a = find_driver(local_44_d, 2)) > 0 && (char)drivers[local_2c_a].absence_races == 0) {
            local_2c_a--;
            for (local_48 = 0; local_48 < 2; local_48++) {
                local_14_b = find_driver(local_44_d, local_48);
                if (local_14_b != 0) {
                    local_14_b--;
                    if ((char)drivers[local_14_b].absence_races != 0) {
                        drivers[local_2c_a].seat = drivers[local_14_b].seat;
                        drivers[local_14_b].seat = 2;
                        break;
                    }
                }
            }
        }
    }
    for (local_44_d = 0; local_44_d < 0xd; local_44_d++) {
        if (teams[local_44_d].position < 5) {
            for (local_2c_a = 0; local_2c_a < 4; local_2c_a++) {
                switch (local_2c_a) {
                case 0:
                    local_50_e = find_designer(local_44_d);
                    if (local_50_e < 0xe && designers[local_50_e].morale < 3) {
                        designers[local_50_e].morale = 3;
                    }
                    break;
                case 1:
                    local_50_e = find_engineer(local_44_d);
                    if (local_50_e < 0xe && engineers[local_50_e].morale < 3) {
                        engineers[local_50_e].morale = 3;
                    }
                    break;
                case 2:
                    local_50_e = find_mechanic(local_44_d);
                    if (local_50_e < 0xe && mechanics[local_50_e].morale < 3) {
                        mechanics[local_50_e].morale = 3;
                    }
                    break;
                case 3:
                    local_50_e = find_commercial_manager(local_44_d);
                    if (local_50_e < 0xe && commercial_managers[local_50_e].morale < 3) {
                        commercial_managers[local_50_e].morale = 3;
                    }
                    break;
                }
            }
        }
    }
    if (FUN_004e5ae0() == 0) {
        FUN_004e59b0(0x36, 0, 0);
    }
}
