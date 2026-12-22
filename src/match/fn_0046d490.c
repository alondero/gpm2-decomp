// MATCH: exact
// Oracle function at virtual address 0x0046d490.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "chassis.h"

extern int unused_0;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int find_control(int value);

void FUN_0046d490(int param_1, int param_2)
{
    int this_start;
    int the_limit;
    int this_loop;
    char *the_text;
    int the_row;
    int the_base;

    this_start = 0;
    the_limit = 3;
    the_row = find_control(0x46);
    the_base = the_row;
    if (param_1 != -1) {
        the_limit = param_1;
        this_start = the_limit;
    }
    the_row = the_row + this_start;
    the_base = the_base + this_start;
    text_colour = 0xb;
    for (this_loop = this_start; the_limit >= (this_loop + 0); this_loop = this_loop + 1) {
        draw_box(page_controls[the_row].left + 0x14,
            page_controls[the_row].top, 0x4a, 0x13, 0);
        LoadStringA(app_instance,
            chassis[page_choice_1][page_choice_2].suspension[(&this_loop)[0]] +
            0x3ab7, &text_buffer, 0xff);
        the_text = &text_buffer;
        draw_text(the_text, page_controls[the_row].left + 0x18,
            page_controls[the_row].top + 3, 0);
        the_row = the_row + 1;
    }
    if (param_2 != 0) {
        if (param_1 == -1) {
            show_area(page_controls[the_base].left + 0x14,
                page_controls[the_base].top, 200, 0x3c);
        }
        else {
            show_area(page_controls[the_base].left + 0x14,
                page_controls[the_base].top, 100, 0x14);
        }
    }
}
