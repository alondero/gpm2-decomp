// MATCH: exact
// Oracle function at virtual address 0x00530580.

#include "window.h"
#include "car.h"

extern char no_key_action[];
extern char draw_race_page[];
extern int DAT_00638ba8;
extern short focus_car;
extern char DAT_00645d10[];
extern char DAT_00645d11[];
extern char DAT_00645d12[];
extern char DAT_00645d13[];
extern char ui_mode;
extern char DAT_0071c798[];
extern int palette_is_black();
extern int load_backdrop();
extern int restore_screen();
extern int show_area();
extern int refresh_weather_button();
extern int draw_car_on_track();
extern int restore_track_area();
extern int restore_area();
extern int fade_to_black();
extern int FUN_004f54e0();
extern int find_window();
extern int update_course_window();
extern int push_window();
extern int pop_window();

void FUN_00530580(int data)
{
    int car_3;
    int car_a;
    int redraw_a;
    int local_3;
    int local_2;
    int the_other_car;
    int the_data;
    int local_1;
    int local_4;

    the_data = data;
    redraw_a = 0;
    if (windows[0].page_draw == (int)draw_race_page && ui_mode == 0xb) {
        redraw_a = 1;
    }
    if (redraw_a != 0) {
        if (palette_is_black() != 0) {
        }
        else {
            fade_to_black((int)no_key_action);
            load_backdrop((int)DAT_0071c798, 0x104);
            restore_screen();
        }
        push_window(0);
    }
    for (the_other_car = 0; the_other_car < 0x27; the_other_car++) {
        *(char *)(DAT_00645d13 + the_other_car * 4) = 0;
    }
    local_2 = *(unsigned char *)(data);
    data++;
    local_4 = *(unsigned char *)(data);
    data++;
    if (redraw_a != 0) {
        if (local_4 == 1) {
            restore_track_area();
            refresh_weather_button(0);
        }
        else {
            if (local_4 == 0) {
                for (car_a = 0; car_a < 0x27; car_a++) {
                    if (cars[car_a].x >= 0 && cars[car_a].x <= 0x278 && cars[car_a].y >= 0 && cars[car_a].y <= 0x190) {
                        restore_area(cars[car_a].x, cars[car_a].y, 8, 8);
                    }
                }
            }
        }
    }
    the_data = data;
    local_3 = 0;
    car_3 = -1;
    for (car_a = 0; local_2 > car_a; car_a++) {
        the_other_car = *(unsigned char *)(data);
        data++;
        local_1 = the_other_car & 0xf;
        the_other_car >>= 4;
        if (car_3 >= the_other_car) {
            local_3 += 0x10;
        }
        car_3 = the_other_car;
        if ((the_other_car += local_3) < 0 || the_other_car >= 0x27) {
        }
        else {
            cars[the_other_car].x = *(unsigned char *)(data) * 3;
            data++;
            cars[the_other_car].y = *(unsigned char *)(data) * 2;
            data++;
            cars[the_other_car].heading = local_1;
            cars[the_other_car].state = *(unsigned char *)(data);
            data++;
            *(char *)(DAT_00645d13 + the_other_car * 4) = 1;
            *(char *)(DAT_00645d10 + the_other_car * 4) = *(char *)(the_other_car * 0x606 + DAT_00638ba8);
            *(char *)(DAT_00645d11 + the_other_car * 4) = *(char *)(the_other_car * 0x606 + DAT_00638ba8 + 2);
            *(char *)(DAT_00645d12 + the_other_car * 4) = *(char *)(the_other_car * 0x606 + DAT_00638ba8 + 0xa);
            if (redraw_a != 0 && ui_mode == 0xb) {
                draw_car_on_track(the_other_car);
            }
        }
    }
    if (redraw_a != 0) {
        show_area(0, 0, 0x280, 0x190);
        pop_window();
        FUN_004f54e0(find_window(1));
        update_course_window(focus_car, 0);
    }
}
