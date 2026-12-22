// MATCH: exact
// Oracle function at virtual address 0x0046afe0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "window.h"

extern int unused_0;
extern int unused_1;
extern unsigned int brake_marker_x;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int page_button_pictures;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_brake_balance(int redraw)
{
    int the_percent;
    int local_1;
    char the_text[200];
    int brake_balance_2;
    int format_2;

    brake_balance_2 = chassis[page_choice_1][page_choice_2].brake_balance;
    if (redraw != 0) {
        restore_area(0xf, 0x165, 0x226, 0xe);
        restore_area(0xd1, 0x17e, 0xb3, 0x10);
    }
    local_1 = brake_balance_2 * 100 / 128;
    the_percent = 100 - local_1;
    draw_picture(0, brake_marker_x, 0x168, 0x10, 0xc, page_button_pictures + 0x9060);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26b3, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(the_text, format_2, local_1, the_percent);
    draw_text(the_text, 0xd1, 0x17e, 0);
    if (redraw != 0) {
        show_area(0x16, 0x165, 0x230, 0x28);
    }
}
