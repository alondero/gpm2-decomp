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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int draw_wrapped_text(char *param_1, unsigned int param_2, int param_3, unsigned char param_4, int param_5, int param_6);
int sprintf();

void draw_qualifying_times_page(void)
{
    struct {
        char *second_optional;
        char *first_optional;
        char *right_third;
        char *left_third;
        char *right_second;
        char *left_second;
        char *right_first;
        char *left_first;
        char *title_format;
        int y;
        char text[200];
    } frame;

    draw_page_background(0x21);
    LoadStringA(app_instance, 0x1c84, &text_buffer, 0xff);
    frame.title_format = &text_buffer;
    sprintf(frame.text, frame.title_format, session_track.name);
    frame.y = 0x3e;
    text_colour = 10;
    draw_wrapped_text(frame.text, 0x13e, frame.y + 2, 10, 9, 400);
    text_colour = 0xe0;
    draw_wrapped_text(frame.text, 0x140, frame.y, 0xe0, 9, 400);
    text_colour = 0xdc;
    frame.y = 0x8a;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    frame.left_first = &text_buffer;
    draw_text(frame.left_first, 6, frame.y, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    frame.right_first = &text_buffer;
    draw_text(frame.right_first, 0x144, frame.y, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    frame.left_second = &text_buffer;
    draw_text(frame.left_second, 0x8e, frame.y, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    frame.right_second = &text_buffer;
    draw_text(frame.right_second, 0x1cb, frame.y, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    frame.left_third = &text_buffer;
    draw_text(frame.left_third, 0xe4, frame.y, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    frame.right_third = &text_buffer;
    draw_text(frame.right_third, 0x223, frame.y, 0);
    if ((unsigned char)session_type == 5) {
        LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
        frame.first_optional = &text_buffer;
        draw_text(frame.first_optional, 0x124, frame.y, 0);
        LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
        frame.second_optional = &text_buffer;
        draw_text(frame.second_optional, 0x263, frame.y, 0);
    }
    if ((unsigned char)session_type < 5) {
    }
}
