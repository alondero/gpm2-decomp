// MATCH: exact
// Oracle function at virtual address 0x0049fa30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "team.h"

extern unsigned short DAT_0066e508;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
int text_width(int param_1, unsigned int param_2);
unsigned char * driver_name(int param_1);
int FUN_004a0a20(int param_1);

void FUN_0049fa30(void)
{
    struct {
        int final_output;
        int final_measure;
        int second_output;
        int second_measure;
        int first_output;
        int first_measure;
        int row;
        int car;
        int row_count;
        int y;
    } f;

    f.row = 0;
    f.y = 0x20;
    if ((DAT_0066e508 & 8) != 0) {
        f.row_count = 3;
    }
    else {
        f.row_count = 6;
    }
    text_colour = 10;
    goto row_loop_test;
row_loop_increment:
    f.row = f.row + 1;
row_loop_test:
    if (f.row < (f.row_count + 0)) {
        {
            f.y = f.y + 0xf;
            f.car = FUN_004a0a20(f.row);
            draw_text(driver_name((int)cars[f.car].driver), 0x2e, f.y, 0);
            LoadStringA(app_instance, 0x1c02, &text_buffer, 0xff);
            f.first_measure = (int)&text_buffer;
            LoadStringA(app_instance, 0x1c02, &text_buffer, 0xff);
            f.first_output = (int)&text_buffer;
            draw_text(f.first_output, 0x11c - text_width(f.first_measure, 0), f.y, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[f.car].team].name * 0x14, 0x9f,
                f.y, 0);
            if (f.row != 0) {
                LoadStringA(app_instance, 0x1c03, &text_buffer, 0xff);
                f.second_measure = (int)&text_buffer;
                LoadStringA(app_instance, 0x1c03, &text_buffer, 0xff);
                f.second_output = (int)&text_buffer;
                draw_text(f.second_output, 0x10e - text_width(f.second_measure, 0), f.y, 0);
            }
            draw_number(f.row + 1, 0x21, f.y, 0);
        }
        goto row_loop_increment;
    }
row_loop_done:
    LoadStringA(app_instance, 0x1c04, &text_buffer, 0xff);
    f.final_measure = (int)&text_buffer;
    LoadStringA(app_instance, 0x1c04, &text_buffer, 0xff);
    f.final_output = (int)&text_buffer;
    draw_text(f.final_output, 0x10e - text_width(f.final_measure, 0), 0x2f, 0);
}
