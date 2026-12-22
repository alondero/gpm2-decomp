// MATCH: exact
// Oracle function at virtual address 0x00484ef0.

#include "car.h"

extern int unused_0;
extern short race_team;
extern short focus_car;
extern short car_count;
extern unsigned char session_type;
extern char text_colour;
extern char DAT_00718788;
extern char DAT_00718884[];
extern char DAT_00718888[];
extern int draw_number();
extern int draw_text();
extern int draw_line();
extern int fill_rectangle();
extern int restore_area();
extern int team_car();
extern int car_is_running();
extern int car_number();

void draw_pick_car_on_track_page(void)
{
    int this_car;
    int this_other_car;
    int the_car;
    int car;
    int colour_4;
    int local_1;
    int local_14;
    int the_number;
    int colour;

    the_car = 0;
    car = team_car(0, race_team);
    this_other_car = team_car(1, race_team);
    this_car = team_car(2, race_team);
    if (DAT_00718788 > 0 && session_type != 5) {
        DAT_00718788 = 0;
    }
    restore_area(0, 0, 0x13a, 0xe6);
    for (; car_count > the_car; the_car++) {
        if (car_is_running(the_car) != 0) {
            local_1 = cars[the_car].y;
            local_14 = cars[the_car].x;
            restore_area(local_14, local_1, 8, 8);
            text_colour = 0xb;
            if (the_car == car) {
                colour = 0xe0;
            }
            else {
                if (the_car == this_other_car) {
                    colour = 0xdc;
                    text_colour = 0xa;
                }
                else {
                    if (the_car == this_car) {
                        colour = 0xb;
                        text_colour = 0xa;
                    }
                    else {
                        if ((cars[focus_car].position + 0) < cars[the_car].position) {
                            colour = 0xb4;
                        }
                        else {
                            colour = 0x32;
                        }
                    }
                }
            }
            if (local_14 + 0x13 >= 0x280) {
                local_14 = 0x26d;
            }
            colour_4 = colour + 1;
            draw_line(local_14 + 1, local_1, local_14 + 0x11, local_1, colour_4);
            draw_line(local_14 + 1, local_1 + 0xd, local_14 + 0x11, local_1 + 0xd, colour_4);
            draw_line(local_14, local_1 + 1, local_14, local_1 + 0xd, colour_4);
            draw_line(local_14 + 0x11, local_1 + 1, local_14 + 0x11, local_1 + 0xd, colour_4);
            fill_rectangle(local_14 + 1, local_1 + 1, local_14 + 0x11, local_1 + 0xc, colour);
            the_number = car_number(the_car);
            if (the_number < 0xa) {
                local_14 += 4;
            }
            draw_number(the_number, local_14 + 3, cars[the_car].y, 0);
            goto LAB_0048531f;
            if (cars[the_car].state == 0x84 || cars[the_car].state == 0x85 || cars[the_car].state == 0x86) {
                draw_text((int)DAT_00718884, local_14 + 7, cars[the_car].y, 0);
            }
            else {
                if (session_type == 5) {
                    if (cars[the_car].position < 9) {
                        local_14 += 4;
                    }
                    draw_number(cars[the_car].position + 1, local_14 + 3, cars[the_car].y, 0);
                }
                else {
                    draw_text((int)DAT_00718888, local_14 + 3, cars[the_car].y, 0);
                }
            }
        }
    LAB_0048531f:
        ;
    }
}
