// MATCH: exact
// Oracle function at virtual address 0x0051c460.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "result.h"
#include "car.h"
#include "lap.h"
#include "team.h"

extern short focus_car;
extern char car_incident;
extern short cars_finished;
extern char team_names;
extern char text_buffer[];
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int scratch_buffer;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text();
int car_in_place(int place);
char * last_name(char *name);
struct lap_time gap_between_cars(int car, int other_car);
unsigned int gap_text(int car, int other_car, char *text, unsigned char flags);
int car_number(int car);
int sprintf();

void draw_cars_near_page(void)
{
    int local_8;
    int this_picture;
    int car_m;
    int local_158;
    int local_15;
    char this_text[152];
    int b;
    int driver_4;
    struct lap_time local_16;
    int local_1[40];
    int n;
    int local_17;
    unsigned int number_6;
    int this_other_car;
    int local_18;
    int this_aiStack_a4[39];
    int team_l;
    int local_26;
    int k;
    int local_168;
    int local_2[40];
    unsigned int the_name;

    for (this_other_car = 0; this_other_car < 0x27; this_other_car = this_other_car + 1) {
        local_2[this_other_car + 1] = this_other_car;
        if (8 <= cars[this_other_car].status) {
            local_1[this_other_car + 1] = -3;
            this_aiStack_a4[this_other_car] = -3;
        }
        else {
            local_1[this_other_car + 1] =
                (((race_times[this_other_car].minutes * 6000 +
                (int)race_times[this_other_car].fraction / 100) * 1 +
                race_times[this_other_car].seconds * 100) * 1 +
                race_times[this_other_car].hours * 360000);
            this_aiStack_a4[this_other_car] = (int)race_times[this_other_car].laps;
        }
    }
    for (this_other_car = 0; this_other_car < 0x26; this_other_car = this_other_car + 1) {
        for (k = 0; k < 0x26; k = k + 1) {
            if (this_aiStack_a4[k] < this_aiStack_a4[k + 1]) {
                local_2[0] = local_1[k + 2];
                local_1[k + 2] = local_1[k + 1];
                local_1[k + 1] = local_2[0];
                local_26 = this_aiStack_a4[k + 1];
                this_aiStack_a4[k + 1] = this_aiStack_a4[k];
                this_aiStack_a4[k] = local_26;
                local_26 = local_2[k + 2];
                local_2[k + 2] = local_2[k + 1];
                local_2[k + 1] = local_26;
                continue;
            }
            if ((this_aiStack_a4[k + 1] == this_aiStack_a4[k]) &&
                (local_1[k + 2] < local_1[k + 1])) {
                local_2[0] = local_1[k + 2];
                local_1[k + 2] = local_1[k + 1];
                local_1[k + 1] = local_2[0];
                local_26 = this_aiStack_a4[k + 1];
                this_aiStack_a4[k + 1] = this_aiStack_a4[k];
                this_aiStack_a4[k] = local_26;
                local_26 = local_2[k + 2];
                local_2[k + 2] = local_2[k + 1];
                local_2[k + 1] = local_26;
                continue;
            }
        }
    }
    n = draw_aligned_text(load_text(0x233b), 0x20, 0x14, 10, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver),
        n, 0x14, 10, 0, 0);
    n = draw_aligned_text(load_text(0x233b), 0x1e, 0x12, 0xdc, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver),
        n, 0x12, 0xe0, 0, 0);
    draw_aligned_text(load_text(0x233c), 0x20, 0x48, 10, 0, 0);
    draw_aligned_text(load_text(0x233c), 0x1e, 0x46, 0xe0, 0, 0);
    draw_aligned_text(load_text(0x233d), 0x142, 0x48, 10, 0, 0);
    draw_aligned_text(load_text(0x233d), 0x140, 0x46, 0xe0, 0, 0);
    driver_4 = (int)cars[focus_car].driver;
    the_name = last_name(driver_name(driver_4));
    team_l = (int)cars[focus_car].team;
    local_15 = (int)cars[focus_car].position + (int)cars_finished;
    this_picture = local_15;
    for (car_m = 0; car_m < 0x1a; car_m = car_m + 1) {
        if (local_2[car_m + 1] == (int)focus_car) break;
    }
    local_1[0] = car_m;
    b = 200;
    draw_picture(this_picture, 0x1e, b, 0x21, 0x21, scratch_buffer);
    n = draw_aligned_text(the_name, 0x43, b, 0xdc, 0, 0);
    text_colour = 0xb;
    n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14,
        0x43, b + 0x20, 0);
    text_colour = 0xdc;
    local_16 = gap_between_cars((int)focus_car, (int)focus_car);
    sprintf(this_text, "%.2d:%.2d.%.3d", (int)local_16.minutes, (int)local_16.seconds,
        (int)local_16.fraction);
    n = draw_text(this_text, n + 10, b + 0x20, 0);
    text_colour = 0xb;
    n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
    text_colour = 0xdc;
    number_6 = car_number((int)focus_car);
    draw_number(number_6, n, b + 0x20, 0);
    draw_picture(teams[team_l].livery, 0x43, b + 0x30, 0x80, 0x1e, graphics_buffer);
    b = 200;
    draw_picture(local_1[0], 0x140, b, 0x21, 0x21, scratch_buffer);
    n = draw_aligned_text(the_name, 0x165, b, 0xdc, 0, 0);
    text_colour = 0xb;
    n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14,
        0x165, b + 0x20, 0);
    text_colour = 0xdc;
    sprintf(this_text, "%d:%.2d:%.2d.%.3d", (int)race_times[focus_car].hours
        , (int)race_times[focus_car].minutes,
        (int)race_times[focus_car].seconds,
        (int)race_times[focus_car].fraction);
    n = draw_text(this_text, n + 10, b + 0x20, 0);
    text_colour = 0xb;
    n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
    text_colour = 0xdc;
    draw_number(number_6, n, b + 0x20, 0);
    draw_picture(teams[team_l].livery, 0x165, b + 0x30, 0x80, 0x1e, graphics_buffer);
    if (0 < this_picture) {
        car_m = car_in_place((this_picture - 1) - (int)cars_finished);
        driver_4 = (int)cars[car_m].driver;
        the_name = last_name(driver_name(driver_4));
        team_l = (int)cars[car_m].team;
        local_15 = (int)cars[car_m].position;
        b = 100;
        draw_picture((int)cars_finished + local_15, 0x1e, b, 0x21, 0x21, scratch_buffer);
        n = draw_aligned_text(the_name, 0x43, b, 0xdc, 0, 0);
        text_colour = 0xb;
        n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14,
            0x43, b + 0x20, 0);
        text_colour = 0xdc;
        if (cars[focus_car].lap <
            cars[car_m].lap) {
            sprintf(this_text, load_text(0x12e0),
                (unsigned int)cars[car_m].lap -
                (unsigned int)cars[focus_car].lap);
        }
        else {
            gap_text((int)focus_car, car_m, this_text, 1);
        }
        n = draw_text(this_text, n + 10, b + 0x20, 0);
        text_colour = 0xb;
        n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
        text_colour = 0xdc;
        number_6 = car_number(car_m);
        draw_number(number_6, n, b + 0x20, 0);
        draw_picture(teams[team_l].livery, 0x43, b + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (0 < local_1[0]) {
        car_m = local_2[local_1[0]];
        driver_4 = (int)cars[car_m].driver;
        the_name = last_name(driver_name(driver_4));
        team_l = (int)cars[car_m].team;
        local_15 = local_1[0] - 1;
        b = 100;
        draw_picture(local_15, 0x140, b, 0x21, 0x21, scratch_buffer);
        n = draw_aligned_text(the_name, 0x165, b, 0xdc, 0, 0);
        text_colour = 0xb;
        n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14,
            0x165, b + 0x20, 0);
        text_colour = 0xdc;
        local_158 = local_1[local_1[0] + 1];
        local_8 = local_1[local_1[0]];
        if (cars[focus_car].lap <
            cars[car_m].lap) {
            sprintf(this_text, load_text(0x12e0),
                (unsigned int)cars[car_m].lap -
                (unsigned int)cars[focus_car].lap);
        }
        else {
            if (local_158 > local_8) {
                local_8 = local_158 - local_8;
            }
            else {
                local_8 = local_8 - local_158;
            }
            local_2[0] = local_8 / 360000;
            local_26 = local_2[0];
            local_8 = local_8 - local_2[0] * 360000;
            local_2[0] = local_8 / 6000;
            local_17 = local_2[0];
            local_8 = local_8 - local_2[0] * 6000;
            local_2[0] = local_8 / 100;
            local_18 = local_2[0];
            local_8 = local_8 - local_2[0] * 100;
            local_168 = local_8;
            sprintf(this_text, "%d:%.2d:%.2d", local_17, local_18, local_168);
        }
        n = draw_text(this_text, n + 10, b + 0x20, 0);
        text_colour = 0xb;
        n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
        text_colour = 0xdc;
        number_6 = car_number(car_m);
        draw_number(number_6, n, b + 0x20, 0);
        draw_picture(teams[team_l].livery, 0x165, b + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (this_picture < 0x19) {
        car_m = car_in_place((this_picture + 1) - (int)cars_finished);
        if ((&car_incident)[car_m] == 0) {
            driver_4 = (int)cars[car_m].driver;
            the_name = last_name(driver_name(driver_4));
            team_l = (int)cars[car_m].team;
            local_15 = (int)cars[car_m].position;
            b = 300;
            draw_picture((int)cars_finished + local_15, 0x1e, b, 0x21, 0x21, scratch_buffer);
            n = draw_aligned_text(the_name, 0x43, b, 0xdc, 0, 0);
            text_colour = 0xb;
            n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14,
                0x43, b + 0x20, 0);
            text_colour = 0xdc;
            if (cars[car_m].lap <
                cars[focus_car].lap) {
                sprintf(this_text, load_text(0x12e0),
                    (unsigned int)cars[focus_car].lap -
                    (unsigned int)cars[car_m].lap);
            }
            else {
                gap_text((int)focus_car, car_m, this_text, 1);
            }
            n = draw_text(this_text, n + 10, b + 0x20, 0);
            text_colour = 0xb;
            n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
            text_colour = 0xdc;
            number_6 = car_number(car_m);
            draw_number(number_6, n, b + 0x20, 0);
            draw_picture(teams[team_l].livery, 0x43, b + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
    if (local_1[0] < 0x19) {
        car_m = local_2[local_1[0] + 2];
        if ((&car_incident)[car_m] == 0) {
            driver_4 = (int)cars[car_m].driver;
            the_name = last_name(driver_name(driver_4));
            team_l = (int)cars[car_m].team;
            local_15 = local_1[0] + 1;
            b = 300;
            draw_picture(local_15, 0x140, b, 0x21, 0x21, scratch_buffer);
            n = draw_aligned_text(the_name, 0x165, b, 0xdc, 0, 0);
            text_colour = 0xb;
            n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14,
                0x165, b + 0x20, 0);
            text_colour = 0xdc;
            local_158 = local_1[local_1[0] + 1];
            local_8 = local_1[local_1[0] + 2];
            if (cars[car_m].lap <
                cars[focus_car].lap) {
                sprintf(this_text, load_text(0x12e0),
                    (unsigned int)cars[focus_car].lap -
                    (unsigned int)cars[car_m].lap);
            }
            else {
                if (local_158 > local_8) {
                    local_8 = local_158 - local_8;
                }
                else {
                    local_8 = local_8 - local_158;
                }
                local_2[0] = local_8 / 360000;
                local_26 = local_2[0];
                local_8 = local_8 - local_2[0] * 360000;
                local_2[0] = local_8 / 6000;
                local_17 = local_2[0];
                local_8 = local_8 - local_2[0] * 6000;
                local_2[0] = local_8 / 100;
                local_18 = local_2[0];
                local_8 = local_8 - local_2[0] * 100;
                local_168 = local_8;
                sprintf(this_text, "%d:%.2d:%.2d", local_17, local_18, local_168);
            }
            n = draw_text(this_text, n + 10, b + 0x20, 0);
            text_colour = 0xb;
            n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
            text_colour = 0xdc;
            number_6 = car_number(car_m);
            draw_number(number_6, n, b + 0x20, 0);
            draw_picture(teams[team_l].livery, 0x165, b + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
}
