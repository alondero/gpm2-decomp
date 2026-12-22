// MATCH: exact
// Oracle function at virtual address 0x005300e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char DAT_0069cf30;
extern short DAT_0069d23c;
extern char team_names;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char DAT_0071c784;
extern char DAT_0071c790;
extern char s__d__d_0071c788[];
extern char s_lastpit_pcx_0071c778[];
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
unsigned char * driver_name(int driver);
int load_backdrop(char *name, unsigned int flags);
int FUN_00519640(void);
int sprintf();

void draw_fastest_pit_times_page(void)
{
    struct frame {
        int ycalc;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        char *record;
        int row;
        int y;
        int x;
        char text[100];
    } f;

    load_backdrop(s_lastpit_pcx_0071c778, 4);
    FUN_00519640();
    text_colour = 10;
    LoadStringA(app_instance, 0x3b14, &text_buffer, 0xff);
    f.text_11 = (int)&text_buffer;
    draw_centred_text(f.text_11, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x3b14, &text_buffer, 0xff);
    f.text_10 = (int)&text_buffer;
    draw_centred_text(f.text_10, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.text_9 = (int)&text_buffer;
    draw_text(f.text_9, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.text_8 = (int)&text_buffer;
    draw_text(f.text_8, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.text_7 = (int)&text_buffer;
    draw_text(f.text_7, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.text_6 = (int)&text_buffer;
    draw_text(f.text_6, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    draw_text(f.text_5, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_text(f.text_4, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_text(f.text_3, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, 0x263, 0x88, 0);
    text_colour = 0xb;
    f.record = &DAT_0069cf30;
    text_colour = 0xb;
    for (f.row = 0; f.row < ((int)DAT_0069d23c + 0); f.row = f.row + 1) {
        f.x = f.row < 0xd ? 7 : 0x145;
        f.ycalc = f.row < 0xd ? f.row << 4 : (f.row - 0xd) << 4;
        f.y = f.ycalc + 0x98;
        sprintf(f.text, &DAT_0071c784, f.row + 1);
        draw_text(f.text, f.x, f.y, 0);
        draw_text(driver_name((int)*(short *)(f.record + 2)), f.x + 0x16, f.y, 0);
        draw_text(&team_names +
            (unsigned int)teams[*(short *)(f.record + 4)].name * 0x14,
            f.x + 0x87, f.y, 0);
        sprintf(f.text, s__d__d_0071c788, (int)*(short *)(f.record + 10), (int)*(short *)(f.record + 0xc));
        draw_text(f.text, f.x + 0xdf, f.y, 0);
        sprintf(f.text, &DAT_0071c790, (int)*(short *)(f.record + 0xe));
        draw_text(f.text, f.x + 0x11f, f.y, 0);
        f.record = f.record + 0x1a;
    }

row_done:
    ;
}
