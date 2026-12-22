// MATCH: exact
// Oracle function at virtual address 0x0045a1d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"

extern short page_context;
extern short minimum_weight;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s________00717960[];
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int chassis_parts_score(int team, int seat);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_chassis_weight(unsigned int team, int seat, int x, int y, int redraw)
{
    char this_text [32];
    char *text;
    char *the_text;
    char *format_a;
    char *format_2;

    chassis[team][seat].weight = chassis_parts_score(team, seat);
    restore_area(x, y, 0x8f, 0x2d);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1a4a, &text_buffer, 0xff);
    text = &text_buffer;
    draw_text(text, x + 5, y + 5, 0);
    LoadStringA(app_instance, 0x1a4b, &text_buffer, 0xff);
    the_text = &text_buffer;
    draw_text(the_text, x + 5, y + 0x19, 0);
    text_colour = 0xb;
    if (page_context == 6) {
        sprintf(this_text, s________00717960);
    }
    else {
        LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
        format_a = &text_buffer;
        sprintf(this_text, format_a, (int)chassis[team][seat].weight
            );
    }
    draw_text(this_text, x + 100, y + 5, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
    format_2 = &text_buffer;
    sprintf(this_text, format_2, (int)minimum_weight);
    draw_text(this_text, x + 100, y + 0x19, 0);
    if (redraw != 0) {
        show_area(x - 1, y - 1, 0x90, 0x2e);
    }
}
