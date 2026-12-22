// MATCH: exact
// Oracle function at virtual address 0x0049fc90.

#include "result.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_007189d4[];
extern char DAT_007189d8[];
extern char DAT_007189ec[];
extern char DAT_007189fc[];
extern char DAT_00718a00[];
extern char DAT_00718a10[];
extern char DAT_00718a38[];
struct block_12 { char bytes[12]; };
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int fill_area();
extern int clear_team_times();
extern int draw_positions_window();
extern int last_split_passed();
extern int split_time();
extern int gap_between_cars();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_race_order(void)
{
    int text_8;
    int text_7;
    char local_5[12];
    int text_6;
    int text_5;
    int text_4;
    int local_28c;
    int car_m;
    int local_3;
    int k;
    int j;
    int local_28;
    int this_position;
    int local_2;
    char local_1[4];
    char local_268[152];
    int other_car_m;
    char local_1cc[4];
    char local_16[152];
    int d;
    int local_12c;
    int split_j;
    int car_4;
    int local_20;
    int local_14;
    int driver_2;
    short local_13;
    char unused_20[8];
    char text_j;
    char unused_14[96];
    char local_9[4];
    char local_8[152];
    int car_2;
    int local_12;

    local_14 = (int)&local_13;
    if ((race_flags & 8) != 0 || session_type != 5) {
        draw_positions_window();
        return;
    }
    else {
        if ((race_flags & 0x200) != 0 || session_type != 5) {
        }
        else {
            clear_team_times();
            return;
        }
    }
    d = 0x20;
    text_colour = 0xa;
    for (this_position = 0; this_position < 0x27; this_position++) {
        car_2 = -1;
        car_m = 0;
        do {
            if (cars[car_m].position == this_position && (local_28c = cars[car_m].status == 5 || cars[car_m].status == 0x19 ? 1 : 0) != 0) {
                car_2 = car_m;
                goto LAB_0049fe1a;
            }
            else {
                car_m++;
            }
        } while (car_m < 0x27);
    LAB_0049fe1a:
        ;
        if (car_2 != -1) {
            *(int *)(local_1 + this_position * 4) = car_2;
            *(int *)(local_1cc + this_position * 4) = (int)((unsigned int)race_times[car_2].minutes * 0x1770 + race_times[car_2].seconds * 0x64) + race_times[car_2].hours * 0x57e40 + race_times[car_2].fraction / 0x64;
            *(int *)(local_9 + this_position * 4) = race_times[car_2].laps;
        }
        else {
            *(int *)(local_1 + this_position * 4) = car_2;
            *(int *)(local_1cc + this_position * 4) = -3;
            *(int *)(local_9 + this_position * 4) = -3;
        }
    }
    for (this_position = 0; this_position < 0x26; this_position++) {
        for (k = 0; k < 0x26; k++) {
            if ((*(int *)(local_8 + k * 4) + 0) > *(int *)(local_9 + k * 4)) {
                local_28 = *(int *)(local_16 + k * 4);
                *(int *)(local_16 + k * 4) = *(int *)(local_1cc + k * 4);
                *(int *)(local_1cc + k * 4) = local_28;
                local_12c = *(int *)(local_8 + k * 4);
                *(int *)(local_8 + k * 4) = *(int *)(local_9 + k * 4);
                *(int *)(local_9 + k * 4) = local_12c;
                local_12c = *(int *)(local_268 + k * 4);
                *(int *)(local_268 + k * 4) = *(int *)(local_1 + k * 4);
                *(int *)(local_1 + k * 4) = local_12c;
                continue;
            }
            if (*(int *)(local_8 + (k + 0) * 4) == *(int *)(local_9 + k * 4) && *(int *)(local_16 + (k + 0) * 4) < *(int *)(local_1cc + k * 4)) {
                local_28 = *(int *)(local_16 + k * 4);
                *(int *)(local_16 + k * 4) = *(int *)(local_1cc + k * 4);
                *(int *)(local_1cc + k * 4) = local_28;
                local_12c = *(int *)(local_8 + k * 4);
                *(int *)(local_8 + k * 4) = *(int *)(local_9 + k * 4);
                *(int *)(local_9 + k * 4) = local_12c;
                local_12c = *(int *)(local_268 + k * 4);
                *(int *)(local_268 + k * 4) = *(int *)(local_1 + k * 4);
                *(int *)(local_1 + k * 4) = local_12c;
                continue;
            }
        }
    }
    for (j = 0; j < 6; j++) {
        d += 0xf;
        car_4 = *(int *)(local_1 + j * 4);
        driver_2 = cars[car_4].driver;
        if (j == 0) {
            other_car_m = car_4;
            split_j = last_split_passed(other_car_m);
            local_3 = split_time(other_car_m, split_j);
        }
        draw_text(driver_name(driver_2), 0x2e, d, 0);
        sprintf((int)&text_j, (int)DAT_007189d4, cars[car_4].lap);
        draw_text((int)&text_j, 0x120 - text_width((int)&text_j, 0), d, 0);
        draw_text((int)(team_names + teams[cars[car_4].team].name * 0x14), 0x9f, d, 0);
        if (cars[car_4].state == 0x82) {
            LoadStringA(app_instance, 0x1c00, (int)text_buffer, 0xff);
            text_4 = (int)text_buffer;
            draw_text(text_4, 0x21, d, 0);
            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
            text_5 = (int)text_buffer;
            draw_text(text_5, 0xd7, d, 0);
        }
        else {
            draw_number(j + 1, 0x21, d, 0);
            if ((cars[car_4].laps_since_pit <= 1 && cars[car_4].lap > 1) || cars[car_4].state == 0x8d) {
                LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                text_6 = (int)text_buffer;
                strcpy((int)&text_j, text_6);
            }
            else {
                if (session_type != 5 || cars[car_4].state == 0x87) {
                    if (session_type == 5) {
                        sprintf((int)&text_j, (int)DAT_007189d8, cars[car_4].race_hours, cars[car_4].race_minutes, cars[car_4].race_seconds, cars[car_4].race_fraction);
                    }
                    else {
                        sprintf((int)&text_j, (int)DAT_007189ec, cars[car_4].lap_minutes, cars[car_4].lap_seconds, cars[car_4].lap_fraction);
                    }
                }
                else {
                    if (j == 0) {
                        text_j = 0;
                    }
                    else {
                        *(struct block_12 *)&local_13 = *(struct block_12 *)(gap_between_cars((int)local_5, other_car_m, car_4));
                        if (local_13 != 0) {
                            LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
                            text_7 = (int)text_buffer;
                            strcpy((int)&text_j, text_7);
                        }
                        else {
                            local_2 = *(short *)(local_14 + 4);
                            local_12 = *(short *)(local_14 + 6);
                            local_20 = *(short *)(local_14 + 8);
                            draw_text((int)DAT_007189fc, 0xd2, d, 0);
                            sprintf((int)&text_j, (int)DAT_00718a00, local_2, local_12, local_20);
                        }
                    }
                }
            }
            draw_text((int)&text_j, 0xd8, d, 0);
        }
    }
    if ((cars[other_car_m].laps_since_pit <= 1 && cars[other_car_m].lap > 1) || cars[other_car_m].state == 0x8d) {
        LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        strcpy((int)&text_j, text_8);
    }
    else {
        if ((race_flags & 8) != 0) {
            sprintf((int)&text_j, (int)DAT_00718a10, cars[other_car_m].lap_hours, cars[other_car_m].lap_minutes, cars[other_car_m].lap_seconds, cars[other_car_m].lap_fraction);
        }
        else {
            if (session_type == 5) {
                sprintf((int)&text_j, "%d.%.2d:%.2d.%.3d", *(short *)(local_3 + 2), *(short *)(local_3 + 4), *(short *)(local_3 + 6), *(short *)(local_3 + 8));
            }
            else {
                sprintf((int)&text_j, (int)DAT_00718a38, *(short *)(local_3 + 4), *(short *)(local_3 + 6), *(short *)(local_3 + 8));
            }
        }
    }
    fill_area(0xd5, 0x2f, 0x3c, 0xf, 0xb);
    draw_text((int)&text_j, 0x107 - text_width((int)&text_j, 0), 0x2f, 0);
}
