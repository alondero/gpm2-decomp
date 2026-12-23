// MATCH: exact
// Oracle function at virtual address 0x0049fc90.

#include "text.h"
#include "result.h"
#include "car.h"
#include "team.h"
#include "lap.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int fill_area();
extern int clear_team_times();
extern int draw_positions_window();
extern int last_split_passed();
extern int split_time();
struct lap_time gap_between_cars(int car, int other_car);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_race_order(void)
{
    int car_m;
    int split_record_9;
    int k;
    int j;
    int swap_k;
    int this_position;
    int this_shown_minutes;
    int order[39];
    int other_car_m;
    int sort_times[39];
    int d;
    int this_swap;
    int split_j;
    int car_4;
    int this_fraction;
    int the_time_fields;
    int driver_2;
    struct lap_time lap_time_2;
    char text_j[100];
    int the_car_laps[39];
    int car_2;
    int the_shown_seconds;

    the_time_fields = (int)&lap_time_2.unknown_00;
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
            if (cars[car_m].position == this_position && (cars[car_m].status == 5 || cars[car_m].status == 0x19 ? 1 : 0) != 0) {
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
            order[this_position] = car_2;
            sort_times[this_position] = (int)((unsigned int)race_times[car_2].minutes * 0x1770 + race_times[car_2].seconds * 0x64) + race_times[car_2].hours * 0x57e40 + race_times[car_2].fraction / 0x64;
            the_car_laps[this_position] = race_times[car_2].laps;
        }
        else {
            order[this_position] = car_2;
            sort_times[this_position] = -3;
            the_car_laps[this_position] = -3;
        }
    }
    for (this_position = 0; this_position < 0x26; this_position++) {
        for (k = 0; k < 0x26; k++) {
            if ((the_car_laps[k + 1]) > the_car_laps[k]) {
                swap_k = sort_times[k + 1];
                sort_times[k + 1] = sort_times[k];
                sort_times[k] = swap_k;
                this_swap = the_car_laps[k + 1];
                the_car_laps[k + 1] = the_car_laps[k];
                the_car_laps[k] = this_swap;
                this_swap = order[k + 1];
                order[k + 1] = order[k];
                order[k] = this_swap;
                continue;
            }
            if (the_car_laps[k + 1] == the_car_laps[k] && sort_times[k + 1] < sort_times[k]) {
                swap_k = sort_times[k + 1];
                sort_times[k + 1] = sort_times[k];
                sort_times[k] = swap_k;
                this_swap = the_car_laps[k + 1];
                the_car_laps[k + 1] = the_car_laps[k];
                the_car_laps[k] = this_swap;
                this_swap = order[k + 1];
                order[k + 1] = order[k];
                order[k] = this_swap;
                continue;
            }
        }
    }
    for (j = 0; j < 6; j++) {
        d += 0xf;
        car_4 = order[j];
        driver_2 = cars[car_4].driver;
        if (j == 0) {
            other_car_m = car_4;
            split_j = last_split_passed(other_car_m);
            split_record_9 = split_time(other_car_m, split_j);
        }
        draw_text(driver_name(driver_2), 0x2e, d, 0);
        sprintf((int)text_j, "%d", cars[car_4].lap);
        draw_text((int)text_j, 0x120 - text_width((int)text_j, 0), d, 0);
        draw_text((int)(team_names + teams[cars[car_4].team].name * 0x14), 0x9f, d, 0);
        if (cars[car_4].state == 0x82) {
            draw_text(load_text(0x1c00), 0x21, d, 0);
            draw_text(load_text(0x1c01), 0xd7, d, 0);
        }
        else {
            draw_number(j + 1, 0x21, d, 0);
            if ((cars[car_4].laps_since_pit <= 1 && cars[car_4].lap > 1) || cars[car_4].state == 0x8d) {
                strcpy((int)text_j, load_text(0x1c01));
            }
            else {
                if (session_type != 5 || cars[car_4].state == 0x87) {
                    if (session_type == 5) {
                        sprintf((int)text_j, "%.1d.%.2d:%.2d.%.3d", cars[car_4].race_hours, cars[car_4].race_minutes, cars[car_4].race_seconds, cars[car_4].race_fraction);
                    }
                    else {
                        sprintf((int)text_j, "%.2d:%.2d.%.3d", cars[car_4].lap_minutes, cars[car_4].lap_seconds, cars[car_4].lap_fraction);
                    }
                }
                else {
                    if (j == 0) {
                        text_j[0] = 0;
                    }
                    else {
                        lap_time_2 = gap_between_cars(other_car_m, car_4);
                        if (lap_time_2.unknown_00 != 0) {
                            strcpy((int)text_j, load_text(0x2672));
                        }
                        else {
                            this_shown_minutes = *(short *)(the_time_fields + 4);
                            the_shown_seconds = *(short *)(the_time_fields + 6);
                            this_fraction = *(short *)(the_time_fields + 8);
                            draw_text("+", 0xd2, d, 0);
                            sprintf((int)text_j, "%.2d:%.2d.%.3d", this_shown_minutes, the_shown_seconds, this_fraction);
                        }
                    }
                }
            }
            draw_text((int)text_j, 0xd8, d, 0);
        }
    }
    if ((cars[other_car_m].laps_since_pit <= 1 && cars[other_car_m].lap > 1) || cars[other_car_m].state == 0x8d) {
        strcpy((int)text_j, load_text(0x1c01));
    }
    else {
        if ((race_flags & 8) != 0) {
            sprintf((int)text_j, "%d:%.2d:%.2d.%.3d", cars[other_car_m].lap_hours, cars[other_car_m].lap_minutes, cars[other_car_m].lap_seconds, cars[other_car_m].lap_fraction);
        }
        else {
            if (session_type == 5) {
                sprintf((int)text_j, "%d.%.2d:%.2d.%.3d", *(short *)(split_record_9 + 2), *(short *)(split_record_9 + 4), *(short *)(split_record_9 + 6), *(short *)(split_record_9 + 8));
            }
            else {
                sprintf((int)text_j, "%.2d:%.2d.%.3d", *(short *)(split_record_9 + 4), *(short *)(split_record_9 + 6), *(short *)(split_record_9 + 8));
            }
        }
    }
    fill_area(0xd5, 0x2f, 0x3c, 0xf, 0xb);
    draw_text((int)text_j, 0x107 - text_width((int)text_j, 0), 0x2f, 0);
}
