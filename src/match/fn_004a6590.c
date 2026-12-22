// MATCH: exact
// Oracle function at virtual address 0x004a6590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0066d410;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int FUN_004a5ce0(int param_1, int param_2);

void draw_transport_page(void)
{
    struct {
        int hh;
        int gg;
        int dd;
        int aa;
        int mm;
        int nn;
        int bb;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int local_8;
    } frame;

    frame.local_8 = 0;
    draw_page_background(0x32);
    draw_picture(0, 0x138, 0x3c, 0x40, 0x20, &DAT_0066d410);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1c52, &text_buffer, 0xff);
    frame.ii = (int)&text_buffer;
    draw_text(frame.ii, 0x1e, 0x40, 4);
    text_colour = 100;
    LoadStringA(app_instance, 0x1c53, &text_buffer, 0xff);
    frame.vv = (int)&text_buffer;
    draw_text(frame.vv, 0x1e, 100, 0);
    LoadStringA(app_instance, 0x1c54, &text_buffer, 0xff);
    frame.ff = (int)&text_buffer;
    draw_text(frame.ff, 0x1e, 0x78, 0);
    LoadStringA(app_instance, 0x1c55, &text_buffer, 0xff);
    frame.ss = (int)&text_buffer;
    draw_text(frame.ss, 0x1e, 0x8c, 0);
    LoadStringA(app_instance, 0x79, &text_buffer, 0xff);
    frame.cc = (int)&text_buffer;
    draw_text(frame.cc, 0x1e, 0xa0, 0);
    LoadStringA(app_instance, 0x881, &text_buffer, 0xff);
    frame.bb = (int)&text_buffer;
    draw_text(frame.bb, 0x1e, 0xd2, 0);
    LoadStringA(app_instance, 0x1c56, &text_buffer, 0xff);
    frame.nn = (int)&text_buffer;
    draw_text(frame.nn, 0x1e, 0xe6, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0xca, &text_buffer, 0xff);
    frame.mm = (int)&text_buffer;
    draw_text(frame.mm, 0x1e, 0x54, 0);
    LoadStringA(app_instance, 0x1c57, &text_buffer, 0xff);
    frame.aa = (int)&text_buffer;
    draw_text(frame.aa, 0x1e, 0xc2, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c58, &text_buffer, 0xff);
    frame.dd = (int)&text_buffer;
    draw_text(frame.dd, 0x1e, 0x108, 0);
    text_colour = 100;
    LoadStringA(app_instance, 0x891, &text_buffer, 0xff);
    frame.gg = (int)&text_buffer;
    draw_text(frame.gg, 0x1e, 0x118, 0);
    text_colour = 100;
    LoadStringA(app_instance, 0x1814, &text_buffer, 0xff);
    frame.hh = (int)&text_buffer;
    draw_text(frame.hh, 0x14e, 0x56, 0);
    for (; frame.local_8 < 7; frame.local_8 = frame.local_8 + 1) {
        FUN_004a5ce0(frame.local_8, 0);
    }
}
