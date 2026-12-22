// MATCH: exact
// Oracle function at virtual address 0x00530580.

#include "window.h"
#include "car.h"

extern int unused_0;
extern char no_key_action[];
extern char draw_race_page[];
extern int DAT_00638ba8;
extern short focus_car;
extern char kept_car_x[];
extern char kept_car_y[];
extern char kept_car_heading[];
extern char car_was_in_packet[];
extern char ui_mode;
extern int palette_is_black();
extern int load_backdrop();
extern int restore_screen();
extern int show_area();
extern int refresh_weather_button();
extern int draw_car_on_track();
extern int restore_track_area();
extern int restore_area();
extern int fade_to_black();
extern int pass_on_redraw_window();
extern int find_window();
extern int update_course_window();
extern int push_window();
extern int pop_window();

void receive_car_places(int data)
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
            load_backdrop("dumrace.pcx", 0x104);
            restore_screen();
        }
        push_window(0);
    }
    for (the_other_car = 0; the_other_car < 0x27; the_other_car++) {
        *(char *)(car_was_in_packet + the_other_car * 4) = 0;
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
            *(char *)(car_was_in_packet + the_other_car * 4) = 1;
            *(char *)(kept_car_x + the_other_car * 4) = *(char *)(the_other_car * 0x606 + DAT_00638ba8);
            *(char *)(kept_car_y + the_other_car * 4) = *(char *)(the_other_car * 0x606 + DAT_00638ba8 + 2);
            *(char *)(kept_car_heading + the_other_car * 4) = *(char *)(the_other_car * 0x606 + DAT_00638ba8 + 0xa);
            if (redraw_a != 0 && ui_mode == 0xb) {
                draw_car_on_track(the_other_car);
            }
        }
    }
    if (redraw_a != 0) {
        show_area(0, 0, 0x280, 0x190);
        pop_window();
        pass_on_redraw_window(find_window(1));
        update_course_window(focus_car, 0);
    }
}
