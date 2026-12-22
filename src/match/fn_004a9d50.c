// MATCH: exact
// Oracle function at virtual address 0x004a9d50.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"

extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_wrapped_text(char *text, unsigned int x, int y, unsigned char param_4, int font, int param_6);
int sprintf();

void draw_qualifying_times_page(void)
{
    char this_text[200];
    char *first_optional_9;
    char *the_title_format;
    char *right_third_a;
    char *left_third_4;
    char *this_right_first;
    char *second_optional_n;
    char *this_left_first;
    char *the_right_second;
    int g;
    char *the_left_second;

    draw_page_background(0x21);
    LoadStringA(app_instance, 0x1c84, &text_buffer, 0xff);
    the_title_format = &text_buffer;
    sprintf(this_text, the_title_format, session_track.name);
    g = 0x3e;
    text_colour = 10;
    draw_wrapped_text(this_text, 0x13e, g + 2, 10, 9, 400);
    text_colour = 0xe0;
    draw_wrapped_text(this_text, 0x140, g, 0xe0, 9, 400);
    text_colour = 0xdc;
    g = 0x8a;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    this_left_first = &text_buffer;
    draw_text(this_left_first, 6, g, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    this_right_first = &text_buffer;
    draw_text(this_right_first, 0x144, g, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    the_left_second = &text_buffer;
    draw_text(the_left_second, 0x8e, g, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    the_right_second = &text_buffer;
    draw_text(the_right_second, 0x1cb, g, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    left_third_4 = &text_buffer;
    draw_text(left_third_4, 0xe4, g, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    right_third_a = &text_buffer;
    draw_text(right_third_a, 0x223, g, 0);
    if ((unsigned char)session_type == 5) {
        LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
        first_optional_9 = &text_buffer;
        draw_text(first_optional_9, 0x124, g, 0);
        LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
        second_optional_n = &text_buffer;
        draw_text(second_optional_n, 0x263, g, 0);
    }
    if ((unsigned char)session_type < 5) {
    }
}
