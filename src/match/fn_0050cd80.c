// MATCH: exact
// Oracle function at virtual address 0x0050cd80.

#include "course.h"
#include "result.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char compare_unsigned[];
extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short first_finisher;
extern char car_incident[];
extern short DAT_0066d200;
extern char laps_to_run[];
extern short car_count;
extern char DAT_0069cbb0[];
extern char season_tracks[];
extern short race_index;
extern char DAT_006b4802[];
extern int FUN_0049d630();
extern int car_in_place();
extern int FUN_0050f5f0();
extern int FUN_0050ffe0();
extern int FUN_005111e0();
extern int FUN_00511300();
extern int part_can_fail();
extern int FUN_0051f8a0();
extern int FUN_00521730();
extern int FUN_00522da0();
extern int memset();
extern int qsort();
extern int rand();

void FUN_0050cd80(void)
{
    int seat_m;
    int roll_9;
    int local_23;
    unsigned char local_2;
    int local_17;
    int local_278;
    int local_6;
    int local_5;
    int car_3;
    int local_4;
    int roll_a;
    int p;
    int local_14;
    int car_5;
    int count_n;
    char unused_4[228];
    unsigned char lap_n;
    int other_team;
    char buffer_5[156];
    int other_car_k;
    int local_3;
    int condition_2;
    int local_174;
    unsigned char count_7;
    int other_car;
    int car_4;
    int local_19;
    int this_car;
    int local_7;
    char local_18[156];

    roll_9 = 0;
    this_car = 0;
    count_7 = 0;
    if (network_mode != 0 && network_player != 0) {
    }
    else {
        this_car = car_in_place(0);
        if (first_finisher != -1 && cars[first_finisher].race_hours >= 2) {
            FUN_0050ffe0(this_car);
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
                FUN_0050f5f0(this_car);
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
            *(char *)((char *)&local_2 + this_car * 6) = (char)this_car;
            *(int *)((char *)&local_3 + this_car * 6) = *(short *)(this_car * 0x606 + DAT_00638ba8 + 0x3a) + *(short *)(this_car * 0x606 + DAT_00638ba8 + 0x2e) * 2;
            local_19 = *(short *)(DAT_006b4802 + cars[this_car].seat * 0x90 + cars[this_car].team * 0x1b0);
            *(int *)((char *)&local_3 + this_car * 6) = (unsigned int)local_19 / 0x64 * 2 - (unsigned int)cars[this_car].field_5a2 / 0xa;
            if ((unsigned int)*(int *)((char *)&local_3 + this_car * 6) < 0) {
                *(int *)((char *)&local_3 + this_car * 6) = 1;
            }
            *(int *)((char *)&local_3 + this_car * 6) += FUN_00511300(this_car);
            *(int *)((char *)&local_3 + this_car * 6) -= FUN_005111e0(this_car);
            if (cars[this_car].lap > 0x32) {
                *(int *)((char *)&local_3 + this_car * 6) += (0x30 - cars[this_car].position) * 0x32;
            }
            else {
                if (cars[this_car].lap > 0x1e) {
                    *(int *)((char *)&local_3 + this_car * 6) += (0x30 - cars[this_car].position) * 0x14;
                }
                else {
                    if (cars[this_car].lap > 0xa) {
                        *(int *)((char *)&local_3 + this_car * 6) += (0x30 - cars[this_car].position) * 5;
                    }
                }
            }
            if (cars[this_car].grid_slot < 8) {
                *(int *)((char *)&local_3 + this_car * 6) += (cars[other_car].qualifying_seconds - cars[this_car].qualifying_seconds) * 0x32;
            }
            if (teams[cars[this_car].team].last_position < 4) {
                *(int *)((char *)&local_3 + this_car * 6) += 0x64;
            }
            if (cars[this_car].lap < 0x23 && teams[cars[this_car].team].last_position > 5) {
                *(int *)((char *)&local_3 + this_car * 6) -= 0x32;
            }
            if ((unsigned int)*(int *)((char *)&local_3 + this_car * 6) < 0xa) {
                *(int *)((char *)&local_3 + this_car * 6) = 0xa;
            }
            *(int *)((char *)&local_3 + this_car * 6) = -1 - *(int *)((char *)&local_3 + this_car * 6);
        }
        qsort((int)&local_3, car_count, 6, (int)compare_unsigned);
        count_7 = 0;
        for (this_car = 0; this_car < 0x27; this_car++) {
            if (cars[this_car].status < 8 || cars[this_car].status == 0x19) {
                count_7++;
            }
        }
        session_track = tracks[*(short *)(season_tracks + race_index * 2)];
        local_7 = session_track.race_hours;
        count_n = session_track.race_minutes;
        car_4 = session_track.race_seconds;
        local_17 = (unsigned short)session_track.race_fraction;
        local_17 += rand() * 0x5dc / 0x7fff;
        while ((unsigned int)local_17 >= 0x3e8) {
            local_17 -= 0x3e8;
            car_4++;
            if (car_4 == 0x3c) {
                car_4 = 0;
                count_n++;
                if (count_n == 0x3c) {
                    count_n = 0;
                    local_7++;
                }
            }
        }
        local_6 = ((local_7 * 0x3c + count_n) * 0x3c + car_4) * 0x3e8 + local_17;
        for (this_car = 0; car_count > this_car; this_car++) {
            if (cars[this_car].position == 0) {
                lap_n = cars[this_car].lap;
                break;
            }
        }
        memset((int)buffer_5, 0, 0x9c);
        for (roll_9 = 0; car_count > roll_9; roll_9++) {
            this_car = *(unsigned char *)((char *)&local_2 + roll_9 * 6);
            local_23 = local_6 + (unsigned int)((local_3 - *(int *)((char *)&local_3 + roll_9 * 6)) * local_6) / local_6;
            if (cars[this_car].state != 0x82 && cars[this_car].state != 0x80 && cars[this_car].state != 0x87 && cars[this_car].state != 0x8e && cars[this_car].status < 8) {
                local_17 = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                if (cars[this_car].lap <= *(short *)laps_to_run) {
                    local_23 = (*(short *)laps_to_run - cars[this_car].lap) * local_23;
                    local_23 = (unsigned int)local_23 / *(short *)laps_to_run;
                }
                local_23 += local_17;
                local_17 = (unsigned int)local_23 % 0x3e8;
                local_23 = (unsigned int)local_23 / 0x3e8;
                car_4 = (unsigned int)local_23 % 0x3c;
                local_23 = (unsigned int)local_23 / 0x3c;
                count_n = (unsigned int)local_23 % 0x3c;
                local_23 = (unsigned int)local_23 / 0x3c;
                local_7 = (unsigned int)local_23 % 0x3c;
                local_17 += rand() * 0x3e8 / 0x7fff;
                while ((unsigned int)local_17 >= 0x3e8) {
                    local_17 -= 0x3e8;
                    car_4++;
                    if (car_4 == 0x3c) {
                        car_4 = 0;
                        count_n++;
                        if (count_n == 0x3c) {
                            count_n = 0;
                            local_7++;
                        }
                    }
                }
                car_4 += rand() * roll_9 * 5 / 0x7fff;
                while (car_4 >= 0x3c) {
                    car_4 -= 0x3c;
                    count_n++;
                    if (count_n == 0x3c) {
                        count_n = 0;
                        local_7++;
                    }
                }
                if (teams[cars[this_car].team].last_position > 3 && rand() * 2 / 0x7fff == 0) {
                    count_n++;
                    if (count_n >= 0x3c) {
                        count_n = 0;
                        local_7++;
                    }
                }
                else {
                    if (teams[cars[this_car].team].last_position > 5) {
                        count_n++;
                        if (count_n >= 0x3c) {
                            count_n = 0;
                            local_7++;
                        }
                        count_n++;
                        if (count_n >= 0x3c) {
                            count_n = 0;
                            local_7++;
                        }
                        count_n++;
                        if (count_n >= 0x3c) {
                            count_n = 0;
                            local_7++;
                        }
                    }
                }
                cars[this_car].race_hours = local_7;
                cars[this_car].race_minutes = count_n;
                cars[this_car].race_seconds = car_4;
                cars[this_car].race_fraction = local_17;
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
                *(int *)(local_18 + this_car * 4) = rand() * car_count / 0x7fff;
            } while (cars[*(int *)(local_18 + this_car * 4)].team == 0xe);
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
                local_14 = 0x55d4a80 - teams[other_team].difficulty * 0xf4240;
                if ((unsigned int)teams[drivers[cars[this_car].driver].team].cash >= local_14) {
                    *(int *)(local_18 + other_car_k * 4) = this_car;
                    other_car_k++;
                }
                else {
                    if (teams[other_team].control == 1 && teams[other_team].engine_test_laps < 0x32) {
                        *(int *)(local_18 + other_car_k * 4) = this_car;
                        other_car_k++;
                    }
                    else {
                        if (teams[other_team].control == 1 && teams[other_team].chassis_test_laps < 0x32) {
                            *(int *)(local_18 + other_car_k * 4) = this_car;
                            other_car_k++;
                        }
                        else {
                            if (drivers[cars[this_car].driver].season_wins >= 0xa) {
                                *(int *)(local_18 + other_car_k * 4) = this_car;
                                other_car_k++;
                            }
                        }
                    }
                }
            }
            if ((char)FUN_0051f8a0(this_car) == 1) {
                *(int *)(local_18 + other_car_k * 4) = this_car;
                other_car_k++;
            }
            else {
                condition_2 = (int)(chassis[other_team][seat_m].condition);
                for (p = 0; p < 0x13; p++) {
                    if (part_can_fail(other_team, seat_m, p) != 0) {
                        if (*(short *)(condition_2) == 0) {
                            *(int *)(local_18 + other_car_k * 4) = this_car;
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
                car_4 = *(int *)(local_18 + this_car * 4);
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
                    local_23 = cars[car_4].race_fraction + ((cars[car_4].race_hours * 0x3c + cars[car_4].race_minutes) * 0x3c + cars[car_4].race_seconds) * 0x3e8;
                    local_5 = local_23;
                    local_23 -= ((unsigned short)session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8) * roll_a;
                    cars[car_4].race_fraction = (unsigned int)local_23 % 0x3e8;
                    cars[car_4].race_seconds = (unsigned int)((unsigned int)local_23 / 0x3e8) % 0x3c;
                    cars[car_4].race_minutes = (unsigned int)((unsigned int)local_23 / 0xea60) % 0x3c;
                    cars[car_4].race_hours = (unsigned int)((unsigned int)local_23 / 0x36ee80) % 0x3c;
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
                *(char *)((char *)&local_2 + roll_9 * 6) = (char)this_car;
                *(int *)((char *)&local_3 + roll_9 * 6) = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                roll_9++;
            }
        }
        count_7 = (char)roll_9;
        qsort((int)&local_3, roll_9, 6, (int)compare_unsigned);
        for (this_car = 0; this_car < roll_9; this_car++) {
            cars[*(unsigned char *)((char *)&local_2 + this_car * 6)].position = this_car;
        }
        if (lap_n == 0) {
            this_car = local_2;
        }
        else {
            if (first_finisher == -1) {
                this_car = DAT_0066d200;
            }
            else {
                this_car = first_finisher;
            }
        }
        local_278 = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
        if (count_7 != car_count) {
            roll_9 = 0;
            for (this_car = 0; car_count > this_car; this_car++) {
                if (cars[this_car].laps_since_pit != *(short *)laps_to_run) {
                    *(char *)((char *)&local_2 + roll_9 * 6) = (char)this_car;
                    *(int *)((char *)&local_3 + roll_9 * 6) = *(short *)laps_to_run - cars[this_car].lap;
                    roll_9++;
                }
            }
            qsort((int)&local_3, roll_9, 6, (int)compare_unsigned);
            car_3 = 0;
            other_car_k = car_3;
            for (this_car = 0; this_car < roll_9; this_car++) {
                for (other_car_k = this_car; roll_9 > other_car_k; other_car_k++) {
                    if (cars[other_car_k].lap == cars[this_car].lap) {
                        car_3 = other_car_k;
                        *(int *)((char *)&local_3 + this_car * 6) = 0x8000 - (cars[other_car_k].race_fraction + ((cars[other_car_k].race_hours * 0x3c + cars[other_car_k].race_minutes) * 0x3c + cars[other_car_k].race_seconds) * 0x3e8);
                    }
                    else {
                        break;
                    }
                }
                other_car_k--;
                if (car_3 != other_car_k) {
                    qsort((int)((char *)&local_3 + this_car * 6), car_3 - other_car_k, 6, (int)compare_unsigned);
                }
            }
            for (this_car = 0; this_car < roll_9; this_car++) {
                cars[*(unsigned char *)((char *)&local_2 + this_car * 6)].position = count_7 + this_car;
            }
        }
        for (this_car = 0; this_car < roll_9; this_car++) {
            if (cars[this_car].position == 0) {
                local_278 = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                break;
            }
        }
        local_4 = (unsigned short)session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8;
        for (this_car = 0; car_count > this_car; this_car++) {
            if (cars[this_car].laps_since_pit == *(short *)laps_to_run && cars[this_car].state == 0x96) {
                local_23 = cars[this_car].race_fraction + ((cars[this_car].race_hours * 0x3c + cars[this_car].race_minutes) * 0x3c + cars[this_car].race_seconds) * 0x3e8;
                if ((unsigned int)local_278 < local_23) {
                    if (teams[cars[this_car].team].last_position > 5 && cars[this_car].position < 4) {
                        cars[this_car].lap = cars[this_car].lap - 2;
                    }
                    local_17 = local_23 - local_278;
                    while ((unsigned int)local_4 < local_17) {
                        (cars[this_car].lap)--;
                        local_17 -= local_4;
                        if (cars[this_car].lap < 2) {
                            break;
                        }
                        if (cars[this_car].lap >= *(short *)laps_to_run) {
                            break;
                        }
                    }
                }
                else {
                    if (local_278 != local_23) {
                        if (teams[cars[this_car].team].last_position >= 4) {
                            cars[this_car].lap = cars[this_car].lap - 2;
                        }
                        local_17 = local_278 - local_23;
                        while ((unsigned int)local_4 < local_17) {
                            (cars[this_car].lap)--;
                            local_17 -= local_4;
                            if (cars[this_car].lap < 2) {
                                break;
                            }
                            if (cars[this_car].lap >= *(short *)laps_to_run) {
                                break;
                            }
                        }
                    }
                }
                cars[this_car].race_fraction = (unsigned int)local_23 % 0x3e8;
                cars[this_car].race_seconds = (unsigned int)((unsigned int)local_23 / 0x3e8) % 0x3c;
                cars[this_car].race_minutes = (unsigned int)((unsigned int)local_23 / 0xea60) % 0x3c;
                cars[this_car].race_hours = (unsigned int)((unsigned int)local_23 / 0x36ee80) % 0x3c;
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
                FUN_00522da0((int)DAT_0069cbb0, this_car, cars[this_car].race_hours, cars[this_car].race_minutes, cars[this_car].race_seconds, cars[this_car].race_fraction, cars[this_car].lap);
                for (p = 0; p < 0x13; p++) {
                    if (part_can_fail(cars[this_car].team, cars[this_car].seat, p) != 0 && teams[cars[this_car].team].control == 1) {
                        condition_2 = (int)(&chassis[cars[this_car].team][cars[this_car].seat].condition[p]);
                        local_174 = cars[this_car].lap - *(int *)(buffer_5 + this_car * 4);
                        if (p <= 7) {
                            *(short *)(condition_2) = *(short *)(condition_2) - (local_174 + rand() * 0xf / 0x7fff);
                        }
                        else {
                            if (p >= 0xb) {
                                *(short *)(condition_2) = *(short *)(condition_2) - (rand() * 5 / 0x7fff + local_174 / 2);
                            }
                        }
                        if (*(short *)(condition_2) < 0) {
                            *(short *)(condition_2) = 0;
                        }
                    }
                }
            }
        }
        FUN_00521730();
    }
}
