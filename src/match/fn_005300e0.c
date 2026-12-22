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
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * driver_name(int param_1);
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_00519640(void);
int sprintf();

void draw_fastest_pit_times_page(void)
{
    struct frame {
        int ycalc;
        int cache10;
        int cache9;
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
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
    f.cache1 = (int)&text_buffer;
    draw_centred_text(f.cache1, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x3b14, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_centred_text(f.cache2, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    draw_text(f.cache3, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    draw_text(f.cache4, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    draw_text(f.cache5, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    draw_text(f.cache6, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    f.cache7 = (int)&text_buffer;
    draw_text(f.cache7, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    f.cache8 = (int)&text_buffer;
    draw_text(f.cache8, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    f.cache9 = (int)&text_buffer;
    draw_text(f.cache9, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    f.cache10 = (int)&text_buffer;
    draw_text(f.cache10, 0x263, 0x88, 0);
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
