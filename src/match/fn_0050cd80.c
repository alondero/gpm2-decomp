// MATCH: exact
// Oracle function at virtual address 0x0050cd80.

#include "rules.h"
#include "course.h"
#include "result.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern char compare_unsigned[];
extern int network_player;
extern int network_mode;
extern short first_finisher;
extern char car_incident[];
extern short car_order;
extern char laps_to_run[];
extern short car_count;
extern short race_index;
extern int FUN_0049d630();
extern int car_in_place();
extern int play_out_last_laps();
extern int end_race_at_two_hours();
extern int setup_penalty();
extern int race_strength();
extern int part_can_fail();
extern int setup_is_extreme();
extern int sort_running_order();
extern int add_race_time();
extern int memset();
extern int qsort();
extern int rand();

void play_out_race(void)
{
    int seat_m;
    int roll_9;
    int time_n;
    unsigned char order_table_5[232];
    int time_fraction;
    int time_6;
    int total_time_2;
    int the_time;
    int car_3;
    int time_5;
    int roll_a;
    int p;
    int difficulty_9;
    int car_5;
    int count_n;
    unsigned char lap_n;
    int other_team;
    char buffer_5[156];
    int other_car_k;
    int table_j;
    int condition_2;
    int laps_driven;
    unsigned char count_7;
    int other_car;
    int car_4;
    int top_speed_l;
    int this_car;
    int race_hours_2;
    int the_random_order[39];

    roll_9 = 0;
    this_car = 0;
    count_7 = 0;
    if (network_mode != 0 && network_player != 0) {
    }
    else {
        this_car = car_in_place(0);
        if (first_finisher != -1 && cars[first_finisher].race_hours >= 2) {
            end_race_at_two_hours(this_car);
            return;
        }
        else {
            if (cars[this_car].lap + 3 >= cars[this_car].lap_target || first_finisher != -1) {
                if (first_finisher != -1) {
                    this_car = first_finisher;
                    cars[this_car].track_position = course.point_count * 2;
                    cars[this_car].state = 0x87;
                    *(char *)(car_incident + this_car) = 0;
                }
                play_out_last_laps(this_car);
                return;
            }
        }
        for (car_5 = 0; car_5 < 0x27; car_5++) {
            if (cars[car_5].grid_slot == 0) {
                break;
            }
        }
        for (other_car = 0; other_car < 0x27; other_car++) {
            if (cars[other_car].grid_slot == 8) {
                break;
            }
        }
        for (this_car = 0; car_count > this_car; this_car++) {
            FUN_0049d630(this_car);
            *(char *)((char *)order_table_5 + this_car * 6) = (char)this_car;
            *(int *)((char *)&table_j + this_car * 6) = cars[this_car].corner_speed[0] + cars[this_car].straight_speed[0] * 2;
            top_speed_l = chassis[cars[this_car].team][cars[this_car].seat].top_speed;
            *(int *)((char *)&table_j + this_car * 6) = (unsigned int)top_speed_l / 0x64 * 2 - (unsigned int)cars[this_car].brake_slowdown / 0xa;
            if ((unsigned int)*(int *)((char *)&table_j + this_car * 6) < 0) {
                *(int *)((char *)&table_j + this_car * 6) = 1;
            }
            *(int *)((char *)&table_j + this_car * 6) += race_strength(this_car);
            *(int *)((char *)&table_j + this_car * 6) -= setup_penalty(this_car);
            if (cars[this_car].lap > 0x32) {
                *(int *)((char *)&table_j + this_car * 6) += (0x30 - cars[this_car].position) * 0x32;
            }
            else {
                if (cars[this_car].lap > 0x1e) {
                    *(int *)((char *)&table_j + this_car * 6) += (0x30 - cars[this_car].position) * 0x14;
                }
                else {
                    if (cars[this_car].lap > 0xa) {
                        *(int *)((char *)&table_j + this_car * 6) += (0x30 - cars[this_car].position) * 5;
                    }
                }
            }
            if (cars[this_car].grid_slot < 8) {
                *(int *)((char *)&table_j + this_car * 6) += (cars[other_car].qualifying_seconds - cars[this_car].qualifying_seconds) * 0x32;
            }
            if (teams[cars[this_car].team].last_position < 4) {
                *(int *)((char *)&table_j + this_car * 6) += 0x64;
            }
            if (cars[this_car].lap < 0x23 && teams[cars[this_car].team].last_position > 5) {
                *(int *)((char *)&table_j + this_car * 6) -= 0x32;
            }
            if ((unsigned int)*(int *)((char *)&table_j + this_car * 6) < 0xa) {
                *(int *)((char *)&table_j + this_car * 6) = 0xa;
            }
            *(int *)((char *)&table_j + this_car * 6) = -1 - *(int *)((char *)&table_j + this_car * 6);
        }
        qsort((int)&table_j, car_count, 6, (int)compare_unsigned);
        count_7 = 0;
        for (this_car = 0; this_car < 0x27; this_car++) {
            if (cars[this_car].status < 8 || cars[this_car].status == 0x19) {
                count_7++;
            }
        }
        session_track = tracks[rules.season_tracks[race_index]];
        race_hours_2 = session_track.race_hours;
        count_n = session_track.race_minutes;
        car_4 = session_track.race_seconds;
        time_fraction = session_track.race_fraction;
        time_fraction += rand() * 0x5dc / 0x7fff;
        while ((unsigned int)time_fraction >= 0x3e8) {
            time_fraction -= 0x3e8;
            car_4++;
            if (car_4 == 0x3c) {
                car_4 = 0;
                count_n++;
                if (count_n == 0x3c) {
                    count_n = 0;
                    race_hours_2++;
                }
            }
        }
        total_time_2 = ((race_hours_2 * 0x3c + count_n) * 0x3c + car_4) * 0x3e8 + time_fraction;
        for (this_car = 0; car_count > this_car; this_car++) {
            if (cars[this_car].position == 0) {
                lap_n = cars[this_car].lap;
                break;
            }
        }
        memset((int)buffer_5, 0, 0x9c);
        for (roll_9 = 0; car_count > roll_9; roll_9++) {
            this_car = *(unsigned char *)((char *)order_table_5 + roll_9 * 6);
            time_n = total_time_2 + (unsigned int)((table_j - *(int *)((char *)&table_j + roll_9 * 6)) * total_time_2) / total_time_2;
            if (cars[this_car].state != 0x82 && cars[this_car].state != 0x80 && cars[this_car].state != 0x87 && cars[this_car].state != 0x8e && cars[this_car].status < 8) {
                time_fraction = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                if (cars[this_car].lap <= *(short *)laps_to_run) {
                    time_n = (*(short *)laps_to_run - cars[this_car].lap) * time_n;
                    time_n = (unsigned int)time_n / *(short *)laps_to_run;
                }
                time_n += time_fraction;
                time_fraction = (unsigned int)time_n % 0x3e8;
                time_n = (unsigned int)time_n / 0x3e8;
                car_4 = (unsigned int)time_n % 0x3c;
                time_n = (unsigned int)time_n / 0x3c;
                count_n = (unsigned int)time_n % 0x3c;
                time_n = (unsigned int)time_n / 0x3c;
                race_hours_2 = (unsigned int)time_n % 0x3c;
                time_fraction += rand() * 0x3e8 / 0x7fff;
                while ((unsigned int)time_fraction >= 0x3e8) {
                    time_fraction -= 0x3e8;
                    car_4++;
                    if (car_4 == 0x3c) {
                        car_4 = 0;
                        count_n++;
                        if (count_n == 0x3c) {
                            count_n = 0;
                            race_hours_2++;
                        }
                    }
                }
                car_4 += rand() * roll_9 * 5 / 0x7fff;
                while (car_4 >= 0x3c) {
                    car_4 -= 0x3c;
                    count_n++;
                    if (count_n == 0x3c) {
                        count_n = 0;
                        race_hours_2++;
                    }
                }
                if (teams[cars[this_car].team].last_position > 3 && rand() * 2 / 0x7fff == 0) {
                    count_n++;
                    if (count_n >= 0x3c) {
                        count_n = 0;
                        race_hours_2++;
                    }
                }
                else {
                    if (teams[cars[this_car].team].last_position > 5) {
                        count_n++;
                        if (count_n >= 0x3c) {
                            count_n = 0;
                            race_hours_2++;
                        }
                        count_n++;
                        if (count_n >= 0x3c) {
                            count_n = 0;
                            race_hours_2++;
                        }
                        count_n++;
                        if (count_n >= 0x3c) {
                            count_n = 0;
                            race_hours_2++;
                        }
                    }
                }
                cars[this_car].race_hours = race_hours_2;
                cars[this_car].race_minutes = count_n;
                cars[this_car].race_seconds = car_4;
                cars[this_car].race_fraction = time_fraction;
                *(int *)(buffer_5 + this_car * 4) = cars[this_car].lap;
                cars[this_car].lap = *(char *)laps_to_run;
                cars[this_car].state = 0x96;
            }
        }
        roll_9 = rand() * 6 / 0x7fff + 6;
        if (lap_n != 0) {
            roll_9 = rand() * 5 / 0x7fff + 5;
        }
        for (this_car = 0; this_car < roll_9; this_car++) {
            do {
                the_random_order[this_car] = rand() * car_count / 0x7fff;
            } while (cars[the_random_order[this_car]].team == 0xe);
        }
        other_car_k = 0;
        for (this_car = 0; this_car < 0x27; this_car++) {
            if (*(int *)(buffer_5 + this_car * 4) >= *(short *)laps_to_run) {
                continue;
            }
            if (cars[this_car].state == 0x87) {
                continue;
            }
            if (cars[this_car].state == 0x8e) {
                continue;
            }
            other_team = cars[this_car].team;
            seat_m = cars[this_car].seat;
            if (teams[other_team].difficulty > 0) {
                difficulty_9 = 0x55d4a80 - teams[other_team].difficulty * 0xf4240;
                if ((unsigned int)teams[drivers[cars[this_car].driver].team].cash >= difficulty_9) {
                    the_random_order[other_car_k] = this_car;
                    other_car_k++;
                }
                else {
                    if (teams[other_team].control == 1 && teams[other_team].engine_test_laps < 0x32) {
                        the_random_order[other_car_k] = this_car;
                        other_car_k++;
                    }
                    else {
                        if (teams[other_team].control == 1 && teams[other_team].chassis_test_laps < 0x32) {
                            the_random_order[other_car_k] = this_car;
                            other_car_k++;
                        }
                        else {
                            if (drivers[cars[this_car].driver].season_wins >= 0xa) {
                                the_random_order[other_car_k] = this_car;
                                other_car_k++;
                            }
                        }
                    }
                }
            }
            if ((char)setup_is_extreme(this_car) == 1) {
                the_random_order[other_car_k] = this_car;
                other_car_k++;
            }
            else {
                condition_2 = (int)(chassis[other_team][seat_m].condition);
                for (p = 0; p < 0x13; p++) {
                    if (part_can_fail(other_team, seat_m, p) != 0) {
                        if (*(short *)(condition_2) == 0) {
                            the_random_order[other_car_k] = this_car;
                            other_car_k++;
                            break;
                        }
                        else {
                            condition_2 += 2;
                        }
                    }
                    else {
                        condition_2 += 2;
                    }
                }
            }
        }
        if (count_7 - roll_9 > 8) {
            for (this_car = 0; this_car < roll_9; this_car++) {
                car_4 = the_random_order[this_car];
                if (car_4 < 0) {
                    continue;
                }
                if (car_4 >= 0x27) {
                    continue;
                }
                if (cars[car_4].lap >= *(short *)laps_to_run && cars[car_4].state == 0x96 && cars[car_4].state != 0x8e) {
                    roll_a = *(short *)laps_to_run - *(int *)(buffer_5 + car_4 * 4);
                    if (roll_a > 2) {
                        roll_a = rand() * roll_a / 0x7fff + 1;
                    }
                    if (roll_a < 1) {
                        roll_a = 1;
                    }
                    cars[car_4].lap = cars[car_4].lap - roll_a;
                    if (roll_a < 4) {
                        *(char *)(car_incident + car_4) = (rand() << 4) / 0x7fff;
                        if (*(char *)(car_incident + car_4) == 0 || *(char *)(car_incident + car_4) == 0xd || *(char *)(car_incident + car_4) == 0xe || *(char *)(car_incident + car_4) == 0x47 || *(char *)(car_incident + car_4) == 0x10) {
                            *(char *)(car_incident + car_4) = 0xa;
                        }
                        cars[car_4].state = 0x82;
                    }
                    time_n = cars[car_4].race_fraction + ((cars[car_4].race_hours * 0x3c + cars[car_4].race_minutes) * 0x3c + cars[car_4].race_seconds) * 0x3e8;
                    the_time = time_n;
                    time_n -= (session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8) * roll_a;
                    cars[car_4].race_fraction = (unsigned int)time_n % 0x3e8;
                    cars[car_4].race_seconds = (unsigned int)((unsigned int)time_n / 0x3e8) % 0x3c;
                    cars[car_4].race_minutes = (unsigned int)((unsigned int)time_n / 0xea60) % 0x3c;
                    cars[car_4].race_hours = (unsigned int)((unsigned int)time_n / 0x36ee80) % 0x3c;
                    if (cars[car_4].race_hours > 1) {
                    }
                    count_7--;
                }
            }
        }
        roll_9 = 0;
        for (this_car = 0; car_count > this_car; this_car++) {
            cars[this_car].laps_since_pit = cars[this_car].lap;
            if (cars[this_car].laps_since_pit == *(short *)laps_to_run) {
                *(char *)((char *)order_table_5 + roll_9 * 6) = (char)this_car;
                *(int *)((char *)&table_j + roll_9 * 6) = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                roll_9++;
            }
        }
        count_7 = (char)roll_9;
        qsort((int)&table_j, roll_9, 6, (int)compare_unsigned);
        for (this_car = 0; this_car < roll_9; this_car++) {
            cars[*(unsigned char *)((char *)order_table_5 + this_car * 6)].position = this_car;
        }
        if (lap_n == 0) {
            this_car = order_table_5[0];
        }
        else {
            if (first_finisher == -1) {
                this_car = car_order;
            }
            else {
                this_car = first_finisher;
            }
        }
        time_6 = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
        if (count_7 != car_count) {
            roll_9 = 0;
            for (this_car = 0; car_count > this_car; this_car++) {
                if (cars[this_car].laps_since_pit != *(short *)laps_to_run) {
                    *(char *)((char *)order_table_5 + roll_9 * 6) = (char)this_car;
                    *(int *)((char *)&table_j + roll_9 * 6) = *(short *)laps_to_run - cars[this_car].lap;
                    roll_9++;
                }
            }
            qsort((int)&table_j, roll_9, 6, (int)compare_unsigned);
            car_3 = 0;
            other_car_k = car_3;
            for (this_car = 0; this_car < roll_9; this_car++) {
                for (other_car_k = this_car; roll_9 > other_car_k; other_car_k++) {
                    if (cars[other_car_k].lap == cars[this_car].lap) {
                        car_3 = other_car_k;
                        *(int *)((char *)&table_j + this_car * 6) = 0x8000 - (cars[other_car_k].race_fraction + ((cars[other_car_k].race_hours * 0x3c + cars[other_car_k].race_minutes) * 0x3c + cars[other_car_k].race_seconds) * 0x3e8);
                    }
                    else {
                        break;
                    }
                }
                other_car_k--;
                if (car_3 != other_car_k) {
                    qsort((int)((char *)&table_j + this_car * 6), car_3 - other_car_k, 6, (int)compare_unsigned);
                }
            }
            for (this_car = 0; this_car < roll_9; this_car++) {
                cars[*(unsigned char *)((char *)order_table_5 + this_car * 6)].position = count_7 + this_car;
            }
        }
        for (this_car = 0; this_car < roll_9; this_car++) {
            if (cars[this_car].position == 0) {
                time_6 = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                break;
            }
        }
        time_5 = session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8;
        for (this_car = 0; car_count > this_car; this_car++) {
            if (cars[this_car].laps_since_pit == *(short *)laps_to_run && cars[this_car].state == 0x96) {
                time_n = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                if ((unsigned int)time_6 < time_n) {
                    if (teams[cars[this_car].team].last_position > 5 && cars[this_car].position < 4) {
                        cars[this_car].lap = cars[this_car].lap - 2;
                    }
                    time_fraction = time_n - time_6;
                    while ((unsigned int)time_5 < time_fraction) {
                        cars[this_car].lap--;
                        time_fraction -= time_5;
                        if (cars[this_car].lap < 2) {
                            break;
                        }
                        if (cars[this_car].lap >= *(short *)laps_to_run) {
                            break;
                        }
                    }
                }
                else {
                    if (time_6 != time_n) {
                        if (teams[cars[this_car].team].last_position >= 4) {
                            cars[this_car].lap = cars[this_car].lap - 2;
                        }
                        time_fraction = time_6 - time_n;
                        while ((unsigned int)time_5 < time_fraction) {
                            cars[this_car].lap--;
                            time_fraction -= time_5;
                            if (cars[this_car].lap < 2) {
                                break;
                            }
                            if (cars[this_car].lap >= *(short *)laps_to_run) {
                                break;
                            }
                        }
                    }
                }
                cars[this_car].race_fraction = (unsigned int)time_n % 0x3e8;
                cars[this_car].race_seconds = (unsigned int)((unsigned int)time_n / 0x3e8) % 0x3c;
                cars[this_car].race_minutes = (unsigned int)((unsigned int)time_n / 0xea60) % 0x3c;
                cars[this_car].race_hours = (unsigned int)((unsigned int)time_n / 0x36ee80) % 0x3c;
            }
        }
        for (this_car = 0; car_count > this_car; this_car++) {
            race_times[this_car].hours = cars[this_car].race_hours;
            race_times[this_car].minutes = cars[this_car].race_minutes;
            race_times[this_car].seconds = cars[this_car].race_seconds;
            race_times[this_car].fraction = cars[this_car].race_fraction;
            race_times[this_car].laps = cars[this_car].lap;
            race_times[this_car].driver = cars[this_car].driver;
            race_times[this_car].team = cars[this_car].team;
        }
        for (this_car = 0; this_car < 0x27; this_car++) {
            if (cars[this_car].status < 8 || cars[this_car].status == 0x19) {
                add_race_time((int)race_finishers, this_car, cars[this_car].race_hours, cars[this_car].race_minutes, cars[this_car].race_seconds, cars[this_car].race_fraction, cars[this_car].lap);
                for (p = 0; p < 0x13; p++) {
                    if (part_can_fail(cars[this_car].team, cars[this_car].seat, p) != 0 && teams[cars[this_car].team].control == 1) {
                        condition_2 = (int)(&chassis[cars[this_car].team][cars[this_car].seat].condition[p]);
                        laps_driven = cars[this_car].lap - *(int *)(buffer_5 + this_car * 4);
                        if (p <= 7) {
                            *(short *)(condition_2) = *(short *)(condition_2) - (laps_driven + rand() * 0xf / 0x7fff);
                        }
                        else {
                            if (p >= 0xb) {
                                *(short *)(condition_2) = *(short *)(condition_2) - (rand() * 5 / 0x7fff + laps_driven / 2);
                            }
                        }
                        if (*(short *)(condition_2) < 0) {
                            *(short *)(condition_2) = 0;
                        }
                    }
                }
            }
        }
        sort_running_order();
    }
}
