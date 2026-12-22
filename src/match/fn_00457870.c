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
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int FUN_00409670(int param_1, int x, int y, int width, int height, int param_6, int param_7);
int draw_page_background(char background);
int FUN_00454370(int redraw);
int FUN_004548b0(int param_1, int redraw);
int FUN_00454a30(int param_1, int param_2, int redraw);
int FUN_00454f30(int component);
int FUN_004654a0(void);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);

void draw_externals_page(void)
{
    struct frame {
        int ccccc;
        int cccc;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int hidden_10;
        int i;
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
        for (f.i = 0; f.i < 8; f.i = f.i + 1) {
            if (f.i + 0xb != 0x10) {
                FUN_00409670(f.i * 2 + 1, page_controls[f.i + 5].left,
                    page_controls[f.i + 5].top, 0x3c, 0x2c, page_button_pictures,
                    0x700);
            }
        }
    }
    for (f.i = 0; f.i < 8; f.i = f.i + 1) {
        FUN_00454f30(f.i + 0xb);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19f0, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_text(f.text_4, 0xf, 0x60, 0);
    LoadStringA(app_instance, 0x19f1, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_centred_text(f.text_3, 0x5a, f.ybase + 0xf0, 0);
    LoadStringA(app_instance, 0x19f2, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_centred_text(f.text_2, 0x5a, f.ybase + 0x12a, 0);
    LoadStringA(app_instance, 0x19f3, &text_buffer, 0xff);
    f.text = (int)&text_buffer;
    draw_centred_text(f.text, 0x5a, f.ybase + 0x14a, 0);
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
