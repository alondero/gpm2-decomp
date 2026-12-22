// MATCH: exact
// Oracle function at virtual address 0x0049fa30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "team.h"

extern unsigned short race_flags;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int car_in_place(int place);

void clear_team_times(void)
{
    int this_row_count;
    int final_measure_3;
    int the_row;
    int this_second_output;
    int b;
    int second_measure_2;
    int the_final_output;
    int first_output_5;
    int this_first_measure;
    int other_car;

    the_row = 0;
    b = 0x20;
    if ((race_flags & 8) != 0) {
        this_row_count = 3;
    }
    else {
        this_row_count = 6;
    }
    text_colour = 10;
    goto row_loop_test;
row_loop_increment:
    the_row = the_row + 1;
row_loop_test:
    if (the_row < (this_row_count + 0)) {
        {
            b = b + 0xf;
            other_car = car_in_place(the_row);
            draw_text(driver_name((int)cars[other_car].driver), 0x2e, b, 0);
            LoadStringA(app_instance, 0x1c02, &text_buffer, 0xff);
            this_first_measure = (int)&text_buffer;
            LoadStringA(app_instance, 0x1c02, &text_buffer, 0xff);
            first_output_5 = (int)&text_buffer;
            draw_text(first_output_5, 0x11c - text_width(this_first_measure, 0), b, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[other_car].team].name * 0x14, 0x9f,
                b, 0);
            if (the_row != 0) {
                LoadStringA(app_instance, 0x1c03, &text_buffer, 0xff);
                second_measure_2 = (int)&text_buffer;
                LoadStringA(app_instance, 0x1c03, &text_buffer, 0xff);
                this_second_output = (int)&text_buffer;
                draw_text(this_second_output, 0x10e - text_width(second_measure_2, 0), b, 0);
            }
            draw_number(the_row + 1, 0x21, b, 0);
        }
        goto row_loop_increment;
    }
row_loop_done:
    LoadStringA(app_instance, 0x1c04, &text_buffer, 0xff);
    final_measure_3 = (int)&text_buffer;
    LoadStringA(app_instance, 0x1c04, &text_buffer, 0xff);
    the_final_output = (int)&text_buffer;
    draw_text(the_final_output, 0x10e - text_width(final_measure_3, 0), 0x2f, 0);
}
