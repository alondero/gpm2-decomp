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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int draw_page_background(char param_1);
int FUN_00454370(int param_1);
int FUN_00454760(int param_1, int param_2);
int FUN_00454f30(int param_1);
int FUN_004654a0(void);
int draw_bar(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);

void draw_internals_page(void)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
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
    frame.ii = (int)&text_buffer;
    draw_text(frame.ii, 0xf, 0x60, 0);
    LoadStringA(app_instance, 0x19f1, &text_buffer, 0xff);
    frame.vv = (int)&text_buffer;
    draw_centred_text(frame.vv, 0x5a, frame.base + 0xf0, 0);
    LoadStringA(app_instance, 0x19f2, &text_buffer, 0xff);
    frame.ff = (int)&text_buffer;
    draw_centred_text(frame.ff, 0x5a, frame.base + 0x12a, 0);
    LoadStringA(app_instance, 0x19f3, &text_buffer, 0xff);
    frame.ss = (int)&text_buffer;
    draw_centred_text(frame.ss, 0x5a, frame.base + 0x14a, 0);
    LoadStringA(app_instance, 0x19f4, &text_buffer, 0xff);
    frame.cc = (int)&text_buffer;
    draw_text(frame.cc, 0xf, frame.base + 0x102, 0);
    LoadStringA(app_instance, 0x19f5, &text_buffer, 0xff);
    frame.cccc = (int)&text_buffer;
    draw_text(frame.cccc, 0xf, frame.base + 0x110, 0);
    draw_picture(0, 0x34, 0x6f, 5, 0x2c, page_button_pictures + 0xe2e0);
    draw_bar(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (page_context != 6) {
        FUN_00454370(0);
    }
}
