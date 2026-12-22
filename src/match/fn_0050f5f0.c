// MATCH: exact
// Oracle function at virtual address 0x0050f5f0.

#include "course.h"
#include "result.h"
#include "track.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char DAT_0065125c[];
extern char DAT_00651258[];
extern short car_count;
extern int time_per_point;
extern char DAT_0069cbb0[];
extern int clear_result_table();
extern int add_result();
extern int rand();

void play_out_last_laps(int car)
{
    int local_200_o;
    int lap_j;
    int local_1fc;
    int car_e;
    char local_148_m[4];
    int c;
    int local_1ec_b;
    char local_1e8_c[4];
    char local_1e4_d[152];
    int count_8;
    int car_5;
    char local_144_m[152];
    int local_a8_h;
    int local_a4_h;
    int local_a0_h;
    char local_9c_p[4];
    char local_98_a[152];

    count_8 = 0;
    if (cars[car].track_position >> 1 <= course.point_count) {
        local_200_o = course.point_count - (cars[car].track_position >> 1);
    }
    else {
        local_200_o = 1;
    }
    lap_j = cars[car].lap_target - cars[car].lap;
    local_a4_h = current_track.fastest_lap_fraction + (current_track.fastest_lap_minutes * 0x3c + current_track.fastest_lap_seconds) * 0x3e8;
    local_a0_h = (local_200_o + 0) * time_per_point;
    local_a0_h += lap_j * local_a4_h;
    for (car_e = 0; car_count > car_e; car_e++) {
        if (cars[car_e].status < 8) {
            local_1fc = race_times[car_e].fraction + ((race_times[car_e].hours * 0x3c + race_times[car_e].minutes) * 0x3c + race_times[car_e].seconds) * 0x3e8;
            local_1fc += cars[car_e].lap_fraction + (cars[car_e].lap_minutes * 0x3c + cars[car_e].lap_seconds) * 0x3e8;
            local_1fc += (course.point_count - (cars[car_e].track_position >> 1)) * time_per_point;
            local_1fc += lap_j * local_a4_h;
            local_1fc += rand() * 0xa / 0x7fff;
            cars[car_e].lap = cars[car_e].lap + lap_j;
            if (cars[car_e].state == 0x87 && (cars[car_e].previous_state == 0x86 || cars[car_e].previous_state == 0x85)) {
                (cars[car_e].lap)--;
            }
            cars[car_e].race_fraction = (unsigned int)local_1fc % 0x3e8;
            cars[car_e].race_seconds = (unsigned int)((unsigned int)local_1fc / 0x3e8) % 0x3c;
            cars[car_e].race_minutes = (unsigned int)((unsigned int)local_1fc / 0xea60) % 0x3c;
            cars[car_e].race_hours = (unsigned int)((unsigned int)local_1fc / 0x36ee80) % 0x3c;
        }
        else {
            if (cars[car_e].status == 5 || cars[car_e].status == 0x19 ? 1 : 0) {
            }
        }
    }
    for (car_5 = 0; car_5 < 0x27; car_5++) {
        *(int *)(local_1e8_c + car_5 * 4) = car_5;
        if (!(cars[car_5].status == 5 || cars[car_5].status == 0x19 ? 1 : 0)) {
            *(int *)(local_148_m + car_5 * 4) = -3;
            *(int *)(local_9c_p + car_5 * 4) = -3;
        }
        else {
            count_8++;
            *(int *)(local_148_m + car_5 * 4) = race_times[(&car_5)[0]].seconds * 0x64 + race_times[car_5].hours * 0x57e40 + *(short *)(DAT_0065125c + car_5 * 0xe) / 0x64 + *(short *)(DAT_00651258 + car_5 * 0xe) * 0x1770;
            *(int *)(local_9c_p + car_5 * 4) = race_times[car_5].laps;
        }
    }
    for (car_5 = 0; car_5 < 0x26; car_5++) {
        for (c = 0; c < 0x26; c++) {
            if (*(int *)(local_98_a + c * 4) > *(int *)(local_9c_p + c * 4)) {
                local_1ec_b = *(int *)(local_144_m + c * 4);
                *(int *)(local_144_m + c * 4) = *(int *)(local_148_m + c * 4);
                *(int *)(local_148_m + c * 4) = local_1ec_b;
                local_a8_h = *(int *)(local_98_a + c * 4);
                *(int *)(local_98_a + c * 4) = *(int *)(local_9c_p + c * 4);
                *(int *)(local_9c_p + c * 4) = local_a8_h;
                local_a8_h = *(int *)(local_1e4_d + c * 4);
                *(int *)(local_1e4_d + c * 4) = *(int *)(local_1e8_c + c * 4);
                *(int *)(local_1e8_c + c * 4) = local_a8_h;
                continue;
            }
            if (*(int *)(local_98_a + c * 4) == *(int *)(local_9c_p + c * 4) && *(int *)(local_144_m + c * 4) < *(int *)(local_148_m + c * 4)) {
                local_1ec_b = *(int *)(local_144_m + c * 4);
                *(int *)(local_144_m + c * 4) = *(int *)(local_148_m + c * 4);
                *(int *)(local_148_m + c * 4) = local_1ec_b;
                local_a8_h = *(int *)(local_98_a + c * 4);
                *(int *)(local_98_a + c * 4) = *(int *)(local_9c_p + c * 4);
                *(int *)(local_9c_p + c * 4) = local_a8_h;
                local_a8_h = *(int *)(local_1e4_d + c * 4);
                *(int *)(local_1e4_d + c * 4) = *(int *)(local_1e8_c + c * 4);
                *(int *)(local_1e8_c + c * 4) = local_a8_h;
                continue;
            }
        }
    }
    clear_result_table((int)DAT_0069cbb0);
    for (car_5 = 0; car_5 < count_8; car_5++) {
        car_e = *(int *)(local_1e8_c + car_5 * 4);
        add_result((int)DAT_0069cbb0, car_e, cars[car_e].race_hours, cars[car_e].race_minutes, cars[car_e].race_seconds, cars[car_e].race_fraction, cars[car_e].lap);
    }
}
