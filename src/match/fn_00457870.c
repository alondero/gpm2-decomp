// MATCH: exact
// Oracle function at virtual address 0x00457870.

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
int FUN_004548b0(int param_1, int param_2);
int FUN_00454a30(int param_1, int param_2, int param_3);
int FUN_00454f30(int param_1);
int FUN_004654a0(void);
int draw_bar(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);

void draw_externals_page(void)
{
    struct frame {
        int ccccc;
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int hidden_10;
        int local_10;
        int ybase;
        int hidden_4;
    } f;

    f.hidden_10 = 0x1e240;
    f.hidden_4 = 0x19;
    f.ybase = -0x91;
    draw_page_background(0xb);
    FUN_004654a0();
    FUN_004548b0(0xffffffff, 0);
    FUN_00454a30(0, 6, 0);
    if (page_context == 6) {
        for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
            if (f.local_10 + 0xb != 0x10) {
                FUN_00409670(f.local_10 * 2 + 1, page_controls[f.local_10 + 5].left,
                    page_controls[f.local_10 + 5].top, 0x3c, 0x2c, page_button_pictures,
                    0x700);
            }
        }
    }
    for (f.local_10 = 0; f.local_10 < 8; f.local_10 = f.local_10 + 1) {
        FUN_00454f30(f.local_10 + 0xb);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19f0, &text_buffer, 0xff);
    f.vv = (int)&text_buffer;
    draw_text(f.vv, 0xf, 0x60, 0);
    LoadStringA(app_instance, 0x19f1, &text_buffer, 0xff);
    f.ff = (int)&text_buffer;
    draw_centred_text(f.ff, 0x5a, f.ybase + 0xf0, 0);
    LoadStringA(app_instance, 0x19f2, &text_buffer, 0xff);
    f.ss = (int)&text_buffer;
    draw_centred_text(f.ss, 0x5a, f.ybase + 0x12a, 0);
    LoadStringA(app_instance, 0x19f3, &text_buffer, 0xff);
    f.cc = (int)&text_buffer;
    draw_centred_text(f.cc, 0x5a, f.ybase + 0x14a, 0);
    LoadStringA(app_instance, 0x19f4, &text_buffer, 0xff);
    f.cccc = (int)&text_buffer;
    draw_text(f.cccc, 0xf, f.ybase + 0x102, 0);
    LoadStringA(app_instance, 0x19f5, &text_buffer, 0xff);
    f.ccccc = (int)&text_buffer;
    draw_text(f.ccccc, 0xf, f.ybase + 0x110, 0);
    draw_picture(0, 0x34, 0x6f, 5, 0x2c, page_button_pictures + 0xe2e0);
    draw_bar(0x32, 0xac, 0x50, 8, 0x50, 100, 4);
    if (page_context != 6) {
        FUN_00454370(0);
    }
}
