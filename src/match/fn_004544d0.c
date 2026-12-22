// MATCH: exact
// Oracle function at virtual address 0x004544d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern short page_context;
extern char text_buffer;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int FUN_00409670(int param_1, int x, int y, int width, int height, int param_6, int param_7);
int draw_page_background(char background);
int FUN_00454370(int redraw);
int FUN_00454760(int component, int redraw);
int FUN_00454f30(int component);
int FUN_004654a0(void);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);

void draw_internals_page(void)
{
    struct {
        int cccc;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int unused;
        int row;
        int base;
    } frame;

    frame.unused = 0x1e240;
    frame.base = -0x91;
    draw_page_background(0xc);
    FUN_004654a0();
    text_colour = 0xdc;
    if (page_context == 6) {
        for (frame.row = 0; frame.row < 9; frame.row = frame.row + 1) {
            FUN_00409670(frame.row * 2 + 1, page_controls[frame.row + 5].left,
                page_controls[frame.row + 5].top, 0x3c, 0x2c, page_button_pictures,
                0x700);
        }
    }
    for (frame.row = 0; frame.row < 0xb; frame.row = frame.row + 1) {
        FUN_00454f30(frame.row);
    }
    FUN_00454760(0xffffffff, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19f0, &text_buffer, 0xff);
    frame.text_5 = (int)&text_buffer;
    draw_text(frame.text_5, 0xf, 0x60, 0);
    LoadStringA(app_instance, 0x19f1, &text_buffer, 0xff);
    frame.text_4 = (int)&text_buffer;
    draw_centred_text(frame.text_4, 0x5a, frame.base + 0xf0, 0);
    LoadStringA(app_instance, 0x19f2, &text_buffer, 0xff);
    frame.text_3 = (int)&text_buffer;
    draw_centred_text(frame.text_3, 0x5a, frame.base + 0x12a, 0);
    LoadStringA(app_instance, 0x19f3, &text_buffer, 0xff);
    frame.text_2 = (int)&text_buffer;
    draw_centred_text(frame.text_2, 0x5a, frame.base + 0x14a, 0);
    LoadStringA(app_instance, 0x19f4, &text_buffer, 0xff);
    frame.text = (int)&text_buffer;
    draw_text(frame.text, 0xf, frame.base + 0x102, 0);
    LoadStringA(app_instance, 0x19f5, &text_buffer, 0xff);
    frame.cccc = (int)&text_buffer;
    draw_text(frame.cccc, 0xf, frame.base + 0x110, 0);
    draw_picture(0, 0x34, 0x6f, 5, 0x2c, page_button_pictures + 0xe2e0);
    draw_bar(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (page_context != 6) {
        FUN_00454370(0);
    }
}
