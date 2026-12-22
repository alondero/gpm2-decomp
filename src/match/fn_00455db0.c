// MATCH: exact
// Oracle function at virtual address 0x00455db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int large_buttons;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_gear_ratios(int redraw)
{
    struct {
        int text;
        int text_2;
        int i;
        int x;
    } s;

    s.i = 0;
    if (redraw != 0) {
        restore_area(99, 0x66, 0x73, 0x41);
    }
    draw_picture(0, 0x62, 0x6f, 5, 0x2c, large_buttons + 0x7c10);
    for (; s.i < chassis[page_choice_1][page_choice_2].gears - 1;
        s.i = s.i + 1) {
        s.x = chassis[page_choice_1][page_choice_2].gear_ratio[s.i] + 100;
        draw_picture(0, s.x, 0x6f, 5, 0x2c, large_buttons + 0x7c10);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19f6, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    draw_text(s.text_2, 0x12, 0x67, 0);
    LoadStringA(app_instance, 0x1a08, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    draw_text(s.text, 0x12, 0x77, 0);
    if (redraw != 0) {
        show_area(99, 0x66, 0x73, 0x41);
    }
}
