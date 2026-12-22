// MATCH: exact
// Oracle function at virtual address 0x005185e0.

#include "result.h"
#include "car.h"

extern short pit_board_minutes;
extern char DAT_0066d110[];
extern short car_count;
extern short pit_board_seconds;
extern short pit_board_fraction;
extern unsigned char session_type;
extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int load_backdrop();
extern int draw_big_letters();
extern int car_number();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_pit_board_panel(void)
{
    int format_2;
    int this_format;
    int format_7;
    int format_6;
    int format;
    int format_5;
    int the_format;
    int car_4;
    int other_car_7;
    int the_minutes;
    int q;
    int car_3;
    int a;
    int local_9;
    int fraction_6;
    int position_6;
    char text_j[200];
    int this_seconds;

    a = 0x80;
    q = 0x15a;
    local_9 = 0x15a;
    other_car_7 = 0;
    car_4 = -1;
    car_3 = -1;
    pit_board_minutes = last_lap_times[page_choice_1].minutes;
    pit_board_seconds = last_lap_times[page_choice_1].seconds;
    pit_board_fraction = last_lap_times[page_choice_1].fraction;
    load_backdrop("pitboard.pcx", 0x34);
    text_colour = 0xb;
    draw_big_letters((int)DAT_0066d110, a, q);
    LoadStringA(app_instance, 0x23bd, (int)text_buffer, 0xff);
    the_format = (int)text_buffer;
    sprintf((int)text_j, the_format, car_number(page_choice_1));
    q += 0x19;
    draw_big_letters((int)text_j, a, q);
    if (session_type == 5) {
        position_6 = cars[page_choice_1].position + 1;
        LoadStringA(app_instance, 0x23be, (int)text_buffer, 0xff);
        format_5 = (int)text_buffer;
        sprintf((int)text_j, format_5, position_6);
        q += 0x1b;
        draw_big_letters((int)text_j, a, q);
    }
    else {
        q += 0x1b;
    }
    the_minutes = last_lap_times[page_choice_1].minutes;
    this_seconds = last_lap_times[page_choice_1].seconds;
    fraction_6 = last_lap_times[page_choice_1].fraction;
    LoadStringA(app_instance, 0x23bf, (int)text_buffer, 0xff);
    format = (int)text_buffer;
    sprintf((int)text_j, format, the_minutes, this_seconds, fraction_6);
    q += 0x1a;
    draw_big_letters((int)text_j, a, q);
    position_6 = cars[page_choice_1].position;
    for (other_car_7 = 0; car_count > other_car_7; other_car_7++) {
        if (cars[other_car_7].position == position_6 - 1) {
            car_4 = other_car_7;
        }
        else {
            if (cars[other_car_7].position == position_6 + 1) {
                car_3 = other_car_7;
            }
        }
    }
    a = 0xd8;
    q = 0x158;
    if (car_4 != -1 && session_type == 5) {
        LoadStringA(app_instance, 0x23c0, (int)text_buffer, 0xff);
        format_6 = (int)text_buffer;
        sprintf((int)text_j, format_6, car_number(car_4));
    }
    else {
        LoadStringA(app_instance, 0x23c2, (int)text_buffer, 0xff);
        format_7 = (int)text_buffer;
        sprintf((int)text_j, format_7);
    }
    q += 0x1b;
    draw_big_letters((int)text_j, a, q);
    if (car_3 != -1 && session_type == 5) {
        LoadStringA(app_instance, 0x23c1, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_j, this_format, car_number(car_3));
    }
    else {
        LoadStringA(app_instance, 0x23c3, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text_j, format_2);
    }
    q += 0x1b;
    draw_big_letters((int)text_j, a, q);
}
