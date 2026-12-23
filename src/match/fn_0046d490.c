// MATCH: exact
// Oracle function at virtual address 0x0046d490.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "chassis.h"
#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int app_instance;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int find_control(int value);

void draw_suspension_choices(int choice, int redraw)
{
    int the_base;
    int this_start;
    int the_limit;
    int this_loop;
    int the_row;

    this_start = 0;
    the_limit = 3;
    the_row = find_control(0x46);
    the_base = the_row;
    if (choice != -1) {
        the_limit = choice;
        this_start = the_limit;
    }
    the_row = the_row + this_start;
    the_base = the_base + this_start;
    text_colour = 0xb;
    for (this_loop = this_start; the_limit >= this_loop; this_loop = this_loop + 1) {
        draw_box(page_controls[the_row].left + 0x14, page_controls[the_row].top, 0x4a, 0x13, 0);
        draw_text(load_text(chassis[page_choice_1][page_choice_2].suspension[this_loop] + 0x3ab7), page_controls[the_row].left + 0x18, page_controls[the_row].top + 3, 0);
        the_row = the_row + 1;
    }
    if (redraw != 0) {
        if (choice == -1) {
            show_area(page_controls[the_base].left + 0x14, page_controls[the_base].top, 200, 0x3c);
        }
        else {
            show_area(page_controls[the_base].left + 0x14, page_controls[the_base].top, 100, 0x14);
        }
    }
}
