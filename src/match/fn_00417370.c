// MATCH: exact
// Oracle function at virtual address 0x00417370.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

extern int page_choice_1;
extern int page_choice_3;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_offered_seat(int flags)
{
    int the_left;
    int this_top[1];
    unsigned char *the_text_first;
    unsigned char *the_text_second;
    unsigned char *the_text_else;

    this_top[0] = 0x2b;
    the_left = 0x153;
    if (drivers[page_choice_1].team == player_team) {
        the_left = 0x24;
    }
    text_colour = 0xb;
    if (page_choice_3 == 0) {
        LoadStringA(app_instance, 0x13e, &text_buffer, 0xff);
        the_text_first = &text_buffer;
        draw_text(the_text_first, this_top[0] + the_left, 100, 0);
    }
    else if (page_choice_3 == 1) {
        LoadStringA(app_instance, 0x13f, &text_buffer, 0xff);
        the_text_second = &text_buffer;
        draw_text(the_text_second, this_top[0] + the_left, 100, 0);
    }
    else {
        LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
        the_text_else = &text_buffer;
        draw_text(the_text_else, this_top[0] + the_left, 100, 0);
    }
    if ((flags & 4) == 0) {
        refresh_area(the_left + 0x2b, 100, 10, 0x75);
    }
}
