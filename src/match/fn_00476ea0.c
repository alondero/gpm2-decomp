// MATCH: exact
// Oracle function at virtual address 0x00476ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int frame_controls(int first, int last, unsigned int flags);
int draw_technology_teams(void);

void draw_acquire_technology_page(void)
{
    int text_4;
    int text_5;
    int text_f;
    int text_6;
    int text_8;
    int text_7;
    int cccc;

    draw_page_background(0x27);
    frame_controls(3, page_controls[1].value + 2, 1);
    text_colour = 100;
    draw_technology_teams();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    cccc = draw_text(text_4, 0x25, 0x41, 4) + 10;
    LoadStringA(app_instance, 0x1806, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, cccc, 0x41, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1807, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, 0x32, 0x5a, 0);
    LoadStringA(app_instance, 0x1808, &text_buffer, 0xff);
    text_f = (int)&text_buffer;
    draw_text(text_f, 0xa0, 0x5a, 0);
    LoadStringA(app_instance, 0x1809, &text_buffer, 0xff);
    text_7 = (int)&text_buffer;
    draw_text(text_7, 0x125, 0x5a, 0);
    LoadStringA(app_instance, 0x180a, &text_buffer, 0xff);
    text_8 = (int)&text_buffer;
    draw_text(text_8, 0x32, 0x172, 0);
}
