// MATCH: exact
// Oracle function at virtual address 0x004c5be0.

#include "result.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern char compare_unsigned[];
extern unsigned char raced_track;
extern char car_was_punished[];
extern char finished_track[];
extern unsigned char finished_race;
extern unsigned char pole_driver;
extern int DAT_00638ba8;
extern char car_incident[];
extern char driver_incidents[];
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
extern int time_is_faster();
extern int send_mail();
extern int add_news();
extern int news_count();
extern int set_team_positions();
extern int part_can_fail();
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

void record_race_result(void)
{
    char local_84_d[4];
    char local_80_d[16];
    int seat_index;
    int local_6c_c;
    int count_9;
    int race;
    int best_seconds_p;
    int driver_4;
    int best_minutes_9;
    int best_fraction_k;
    int b;
    int driver_2;
    int driver_a;
    int local_50_e;
    int seat_4;
    int team_2;
    int count_7;
    int local_38_c;
    int local_34_c;
    int local_30_c;
    int local_2c_a;
    char the_buffer[16];
    char local_18_c;
    int race_j;
    int local_c_g;
    int local_8;
    int local_4_l;

    team_2 = 0;
    race_j = race_index;
    count_7 = 0;
    race_index = finished_race;
    local_18_c = (char)raced_track;
    current_track = *(struct track *)finished_track;
    memset((int)the_buffer, 0, 0xe);
    for (driver_a = 0; driver_a < 0x4e; driver_a++) {
        drivers[driver_a].latest_position = 0xff;
        drivers[driver_a].race_points[race_index] = 0;
        drivers[driver_a].result[race_index] = 0xff;
    }
    for (driver_2 = 0; driver_2 < 0x27; driver_2++) {
        race_results[driver_2].team = 0xffff;
    }
    local_38_c = finisher_count;
    for (driver_2 = 0; (driver_2 + 0) < local_38_c; driver_2++) {
        count_7++;
        local_50_e = race_finishers[driver_2].car;
        driver_a = cars[local_50_e].driver;
        race_results[driver_2].driver = race_finishers[driver_2].driver;
        race_results[driver_2].team = race_finishers[driver_2].team;
        race_results[driver_2].laps = race_finishers[driver_2].laps;
        race_results[driver_2].hours = race_finishers[driver_2].hours;
        race_results[driver_2].minutes = race_finishers[driver_2].minutes;
        race_results[driver_2].seconds = race_finishers[driver_2].seconds;
        race_results[driver_2].fraction = race_finishers[driver_2].fraction;
        *(char *)(driver_incidents + driver_2) = *(char *)(car_incident + local_50_e);
        drivers[driver_a].latest_position = *(char *)(local_50_e * 0x606 + DAT_00638ba8 + 0xc);
        drivers[driver_a].latest_points = 0;
        (drivers[driver_a].races)++;
        (drivers[driver_a].season_races)++;
        drivers[driver_a].result[race_index] = (char)driver_2;
        if (cars[local_50_e].lap < 0) {
            drivers[driver_a].result[race_index] = 0xff;
        }
        *(char *)(the_buffer + cars[driver_2].team) = 1;
    }
    local_4_l = *(short *)DAT_0066dc4c + ((*(short *)DAT_0066dc46 * 0x3c + *(short *)DAT_0066dc48) * 0x3c + *(short *)DAT_0066dc4a) * 0x3e8;
    local_c_g = (unsigned short)current_track.pole_fraction + (current_track.pole_minutes * 0x3c + current_track.pole_seconds) * 0x3e8;
    for (local_50_e = 1; count_7 > local_50_e; local_50_e++) {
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
    tracks[raced_track] = current_track;
    for (driver_2 = 0; (unsigned int)driver_2 < 0x14; driver_2++) {
        if (race_results[driver_2].team != -1) {
            driver_a = race_results[driver_2].driver;
            drivers[driver_a].race_points[race_index] = *(char *)(points_for_place + driver_2 * 2);
            if (*(short *)(points_for_place + driver_2 * 2) != 0) {
                (drivers[driver_a].points_finishes)++;
                drivers[driver_a].season_points = ((&drivers[driver_a].season_points)[0] + 0) + *(short *)(points_for_place + driver_2 * 2);
                drivers[driver_a].points = ((&drivers[driver_a].points)[0] + 0) + *(short *)(points_for_place + driver_2 * 2);
                if (driver_2 < 0xd && (local_50_e = race_results[driver_2].team) != -1) {
                    teams[local_50_e].points = teams[local_50_e].points + *(short *)(points_for_place + driver_2 * 2);
                    for (b = 0; b < 0x1a; b++) {
                        if (teams[local_50_e].sponsor_time[b][0] != 0) {
                            teams[local_50_e].sponsor_interest[b] = teams[local_50_e].sponsor_interest[b] + *(short *)(points_for_place + driver_2 * 2) * 0xa;
                        }
                    }
                }
            }
            drivers[driver_a].latest_points = *(char *)(points_for_place + driver_2 * 2);
            book_payment(drivers[driver_a].team, 8, *(short *)(points_for_place + driver_2 * 2) * 0x2710);
        }
    }
    book_payment(drivers[pole_driver].team, 8, 0x2710);
    drivers[pole_driver].season_points = drivers[pole_driver].season_points + points_for_pole;
    drivers[driver_a].race_points[race_index] = drivers[driver_a].race_points[race_index] + points_for_pole;
    drivers[driver_a].latest_points = drivers[driver_a].latest_points + points_for_pole;
    drivers[driver_a].points = drivers[driver_a].points + points_for_pole;
    teams[drivers[pole_driver].team].points = teams[drivers[pole_driver].team].points + points_for_pole;
    for (team_2 = 0; team_2 < 0xd; team_2++) {
        if (teams[team_2].control == 1) {
            for (driver_2 = 0; driver_2 < 0xd; driver_2++) {
                if (race_results[driver_2].team == team_2) {
                    if (teams[team_2].quality < 3 && (teams[team_2].quality + 1) * 2 < driver_2) {
                        local_2c_a = (rand() << 2) / 0x7fff;
                        switch (local_2c_a) {
                        case 0:
                            local_2c_a = find_designer(team_2);
                            if (designers[local_2c_a].morale != 0) {
                                (designers[local_2c_a].morale)--;
                            }
                            break;
                        case 1:
                            local_2c_a = find_engineer(team_2);
                            if (engineers[local_2c_a].morale != 0) {
                                (engineers[local_2c_a].morale)--;
                            }
                            break;
                        case 2:
                            local_2c_a = find_mechanic(team_2);
                            if (mechanics[local_2c_a].morale != 0) {
                                (mechanics[local_2c_a].morale)--;
                            }
                            break;
                        case 3:
                            local_2c_a = find_commercial_manager(team_2);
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
    for (driver_2 = 0; driver_2 < 0xd; driver_2++) {
        if (*(short *)DAT_0066dc42 == driver_2) {
            (teams[driver_2].successive_wins)++;
            (teams[driver_2].wins)++;
            driver_a = *(short *)DAT_0066dc40;
            (drivers[driver_a].wins)++;
            local_2c_a = find_designer(team_2);
            if (designers[local_2c_a].morale < 4) {
                (designers[local_2c_a].morale)++;
            }
            local_2c_a = find_engineer(team_2);
            if (engineers[local_2c_a].morale < 4) {
                (engineers[local_2c_a].morale)++;
            }
            local_2c_a = find_mechanic(team_2);
            if (mechanics[local_2c_a].morale < 4) {
                (mechanics[local_2c_a].morale)++;
            }
            local_2c_a = find_commercial_manager(team_2);
            if (commercial_managers[local_2c_a].morale < 4) {
                (commercial_managers[local_2c_a].morale)++;
            }
            book_payment(driver_2, 0xb, designers[find_designer(driver_2)].race_bonus);
            book_payment(driver_2, 0xc, engineers[find_engineer(driver_2)].race_bonus);
            book_payment(driver_2, 0xd, mechanics[find_mechanic(driver_2)].race_bonus);
            book_payment(driver_2, 0xe, drivers[driver_a].race_bonus);
        }
        else {
            teams[driver_2].successive_wins = 0;
        }
    }
    (teams[*(short *)DAT_0066dc42].season_wins)++;
    if (race_results[1].team != -1) {
        (teams[race_results[1].team].season_seconds)++;
    }
    if (race_results[2].team != -1) {
        (teams[race_results[2].team].season_thirds)++;
    }
    best_minutes_9 = 0x270f;
    best_seconds_p = 0x270f;
    best_fraction_k = 0x270f;
    driver_4 = -1;
    for (driver_2 = 0; driver_2 < 0x27; driver_2++) {
        if (time_is_faster(0, cars[driver_2].best_minutes, cars[driver_2].best_seconds, cars[driver_2].best_fraction, 0, best_minutes_9, best_seconds_p, best_fraction_k) != 0) {
            driver_4 = cars[driver_2].driver;
            best_minutes_9 = cars[driver_2].best_minutes;
            best_seconds_p = cars[driver_2].best_seconds;
            best_fraction_k = cars[driver_2].best_fraction;
        }
    }
    if (driver_4 == -1 || best_minutes_9 == 0x270f) {
        driver_4 = (rand() << 2) / 0x7fff;
        driver_4 = race_finishers[driver_4].car;
        if (cars[driver_4].status < 8) {
            driver_4 = pole_driver;
        }
        else {
            driver_4 = cars[driver_4].driver;
        }
        strcpy((int)(current_track.lap_record_driver), driver_name(driver_4));
        current_track.lap_record_minutes = current_track.fastest_lap_minutes;
        current_track.lap_record_seconds = current_track.fastest_lap_seconds;
        current_track.lap_record_fraction = current_track.fastest_lap_fraction;
    }
    drivers[driver_4].season_points = drivers[driver_4].season_points + DAT_006b37f8;
    teams[drivers[driver_4].team].points = teams[drivers[driver_4].team].points + DAT_006b37f8;
    (drivers[driver_4].fastest_laps)++;
    ((char (*)[174])DAT_006adb6d)[driver_4][race_index] = ((unsigned char (*)[174])DAT_006adb6d)[driver_4][race_index] + DAT_006b37f8;
    if (driver_4 >= 0) {
        book_payment(drivers[driver_4].team, 8, 0x1388);
    }
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].race_ledger[8] != 0) {
            send_mail(player_team, 0, 0xb, teams[player_team].race_ledger[8], raced_track, -1);
        }
    }
    for (player_team = 0; player_team < 0xd; player_team++) {
        for (local_2c_a = 0; local_2c_a < 7; local_2c_a++) {
            if (local_2c_a != 5) {
                teams[player_team].training_result[local_2c_a] = 0;
            }
        }
    }
    set_team_positions();
    for (driver_2 = 0; driver_2 < 0x4e; driver_2++) {
        if (driver_2 < 0xd && teams[driver_2].control != 2) {
            if (teams[driver_2].position == 0 && (race_index == 6 || race_index == 9 || race_index == 0xe)) {
                add_news(7, driver_2, 0);
            }
            if ((race_index == 4 || race_index == 7 || race_index == 0xc) && teams[driver_2].control == 1 && teams[driver_2].last_position + 2 < teams[driver_2].position) {
                add_news(0xe, driver_2, 0);
            }
            if ((race_index == 7 || race_index == 8 || race_index == 0xd) && teams[driver_2].control == 1 && teams[driver_2].points > 0 && teams[driver_2].last_position - 2 > teams[driver_2].position) {
                add_news(0xf, driver_2, 0);
            }
            if (*(short *)DAT_0066dc42 == driver_2 && race_results[1].team == driver_2) {
                add_news(0x13, driver_2, 0);
            }
        }
        if (pole_driver == driver_2) {
            if (drivers[driver_2].result[race_index] == 0) {
                add_news(0x12, driver_2, 0);
            }
            else {
                if (drivers[driver_2].latest_points == 0) {
                    add_news(0x11, driver_2, rand() * 0xa / 0x7fff);
                }
            }
        }
        if (drivers[driver_2].result[race_index] == 1 && drivers[driver_2].wins == 0) {
            add_news(0x30, driver_2, rand() * 0xa / 0x7fff);
        }
        if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].seat == 1 && drivers[driver_2].season_points == 0 && (race_index == 6 || race_index == 0xa || race_index == 0xc)) {
            add_news(2, driver_2, rand() * 0x14 / 0x7fff);
        }
        if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].seat == 0 && drivers[driver_2].season_points == 0 && (race_index == 0xa || race_index == 0xe)) {
            add_news(0x31, driver_2, rand() * 0x14 / 0x7fff);
        }
        if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].latest_points == drivers[driver_2].points && drivers[driver_2].latest_points != 0) {
            add_news(0x32, driver_2, rand() * 0x14 / 0x7fff);
        }
        else {
            if (teams[drivers[driver_2].team].control == 1 && drivers[driver_2].latest_points == drivers[driver_2].season_points && drivers[driver_2].latest_points != 0 && race_index >= 3) {
                add_news(3, driver_2, rand() * 0x14 / 0x7fff);
            }
        }
        if (drivers[driver_2].result[race_index] == 0 && drivers[driver_2].wins == 1) {
            add_news(4, driver_2, rand() * 0x14 / 0x7fff);
        }
        else {
            if ((race_index > 2 || (driver_2 < 0xe && teams[drivers[driver_2].team].control == 1)) && drivers[driver_2].result[race_index] == 0 && drivers[driver_2].season_wins == 1) {
                add_news(0x33, driver_2, rand() * 0x14 / 0x7fff);
            }
        }
        if (race_index >= 3 && drivers[driver_2].result[(unsigned int)race_index - 2] == 0 && drivers[driver_2].result[(unsigned int)race_index - 1] == 0 && drivers[driver_2].result[race_index] == 0) {
            race = race_index;
            count_9 = 0;
            while (race >= 0 && drivers[driver_2].result[race] == 0) {
                race--;
                count_9++;
            }
            add_news(6, driver_2, count_9);
        }
        if (races_in_season - 1 == race_index && drivers[driver_2].position == 0 && teams[drivers[driver_2].team].control != 2 && drivers[driver_2].seat < 2) {
            (drivers[driver_2].championships)++;
            (teams[drivers[driver_2].team].driver_championships)++;
            if (drivers[driver_2].championships == 1) {
                add_news(0xa, driver_2, 0);
            }
            else {
                add_news(9, driver_2, 0);
            }
        }
        if ((char)drivers[driver_2].absence_races != 0) {
            local_2c_a = drivers[driver_2].team;
            if (*(unsigned char *)(car_was_punished + local_2c_a) != 0) {
                send_mail(local_2c_a, 0, 0xa, driver_2, 0, -1);
            }
            else {
                if ((teams[drivers[driver_2].team].insurance_policy[drivers[driver_2].seat] & 2) != 0) {
                    local_8 = (unsigned int)drivers[driver_2].salary / drivers[driver_2].contract_races;
                    send_mail(local_2c_a, 0, 0xa, driver_2, local_8, -1);
                    book_payment(local_2c_a, 7, local_8);
                }
                else {
                    if ((teams[drivers[driver_2].team].insurance_policy[drivers[driver_2].seat] & 4) != 0 && drivers[driver_2].absence_cause == 0x64 && (char)drivers[driver_2].absence_races == 0x64) {
                        drivers[driver_2].absence_races = 0x63;
                        local_8 = (unsigned int)drivers[driver_2].salary / drivers[driver_2].contract_races * drivers[driver_2].contract_races_left;
                        send_mail(local_2c_a, 0, 0xa, driver_2, local_8, -1);
                        book_payment(local_2c_a, 7, local_8);
                    }
                }
            }
            if (drivers[driver_2].absence_cause != 0x64 && --((char)drivers[driver_2].absence_races) <= 0) {
                drivers[driver_2].absence_cause = 0;
                team_2 = drivers[driver_2].team;
                if (teams[team_2].control == 0 && team_2 < 0xe) {
                    for (seat_index = 0; seat_index < 3; seat_index++) {
                        driver_a = find_driver(team_2, seat_index);
                        if (driver_a != 0) {
                            local_6c_c = 0xa - (char)drivers[driver_a - 1].quickness;
                        }
                        else {
                            local_6c_c = 0;
                        }
                        *(char *)(local_80_d + seat_index * 6) = (char)driver_a;
                        *(int *)(local_84_d + seat_index * 6) = local_6c_c;
                    }
                    qsort((int)local_84_d, 3, 6, (int)compare_unsigned);
                    for (seat_index = 0; seat_index < 3; seat_index++) {
                        if (*(int *)(local_84_d + seat_index * 6) != 0) {
                            drivers[*(unsigned char *)(local_80_d + seat_index * 6) - 1].seat = (char)seat_index;
                        }
                    }
                }
            }
        }
        if ((char)drivers[driver_2].latest_position == 0) {
            drivers[driver_2].morale = 4;
        }
        else {
            if ((char)drivers[driver_2].latest_position == 1) {
                drivers[driver_2].morale = (char)drivers[driver_2].morale + 2;
            }
            else {
                if ((char)drivers[driver_2].latest_position == 2) {
                    (drivers[driver_2].morale)++;
                }
                else {
                    if (drivers[driver_2].latest_points != 0) {
                        (drivers[driver_2].morale)++;
                    }
                    else {
                        if (drivers[driver_2].latest_points != 0 && drivers[driver_2].latest_points == drivers[driver_2].season_points) {
                            drivers[driver_2].morale = 4;
                        }
                        else {
                            for (local_2c_a = 0; local_2c_a < 0x1e; local_2c_a++) {
                                if (qualifying_times[local_2c_a].driver == driver_2) {
                                    switch (*(short *)(DAT_006b1cb2 + local_2c_a * 0x1a)) {
                                    case 1:
                                        if (drivers[driver_2].result[race_index] == 0xff) {
                                            (drivers[driver_2].morale)--;
                                        }
                                        break;
                                    case 0:
                                        break;
                                    case 2:
                                        drivers[driver_2].morale = (char)drivers[driver_2].morale - 2;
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
        if ((char)drivers[driver_2].morale < 0 || (char)drivers[driver_2].morale > 0x80) {
            drivers[driver_2].morale = 0;
        }
        if ((char)drivers[driver_2].morale > 4) {
            drivers[driver_2].morale = 4;
        }
    }
    for (driver_2 = 0; driver_2 < 0x4e; driver_2++) {
        if (drivers[driver_2].pays_to_drive != 0 && drivers[driver_2].team < 0xe && drivers[driver_2].result[race_index] != 0xff) {
            book_payment(drivers[driver_2].team, 0x1e, (unsigned int)drivers[driver_2].salary / races_in_season);
        }
    }
    for (driver_2 = 0; driver_2 < 0xd; driver_2++) {
        if (*(unsigned char *)(the_buffer + driver_2) != 0) {
            (teams[driver_2].races)++;
            if (teams[driver_2].control == 0) {
                for (seat_4 = 0; seat_4 < 3; seat_4++) {
                    for (b = 0; b < 0x13; b++) {
                        if (part_can_fail(driver_2, seat_4, b) != 0) {
                            chassis[driver_2][seat_4].condition[b] = rand() * 0xa / 0x7fff + 0x4b;
                        }
                    }
                }
            }
        }
    }
    race_index = race_j;
    current_track = tracks[*(short *)(season_tracks + race_index * 2)];
    for (team_2 = 0; team_2 < 0xe; team_2++) {
        if (teams[team_2].control != 2 && (local_2c_a = find_driver(team_2, 2)) > 0 && (char)drivers[local_2c_a].absence_races == 0) {
            local_2c_a--;
            for (seat_4 = 0; seat_4 < 2; seat_4++) {
                driver_a = find_driver(team_2, seat_4);
                if (driver_a != 0) {
                    driver_a--;
                    if ((char)drivers[driver_a].absence_races != 0) {
                        drivers[local_2c_a].seat = drivers[driver_a].seat;
                        drivers[driver_a].seat = 2;
                        break;
                    }
                }
            }
        }
    }
    for (team_2 = 0; team_2 < 0xd; team_2++) {
        if (teams[team_2].position < 5) {
            for (local_2c_a = 0; local_2c_a < 4; local_2c_a++) {
                switch (local_2c_a) {
                case 0:
                    local_50_e = find_designer(team_2);
                    if (local_50_e < 0xe && designers[local_50_e].morale < 3) {
                        designers[local_50_e].morale = 3;
                    }
                    break;
                case 1:
                    local_50_e = find_engineer(team_2);
                    if (local_50_e < 0xe && engineers[local_50_e].morale < 3) {
                        engineers[local_50_e].morale = 3;
                    }
                    break;
                case 2:
                    local_50_e = find_mechanic(team_2);
                    if (local_50_e < 0xe && mechanics[local_50_e].morale < 3) {
                        mechanics[local_50_e].morale = 3;
                    }
                    break;
                case 3:
                    local_50_e = find_commercial_manager(team_2);
                    if (local_50_e < 0xe && commercial_managers[local_50_e].morale < 3) {
                        commercial_managers[local_50_e].morale = 3;
                    }
                    break;
                }
            }
        }
    }
    if (news_count() == 0) {
        add_news(0x36, 0, 0);
    }
}
