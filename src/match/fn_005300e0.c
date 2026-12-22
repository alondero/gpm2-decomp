// MATCH: exact
// Oracle function at virtual address 0x005300e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char fastest_pit_times;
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
int draw_race_flag(void);
int sprintf();

void draw_fastest_pit_times_page(void)
{
    int the_row;
    int f;
    int text_b;
    int text_2;
    int text_4;
    char *the_record;
    char this_text[100];
    int text_6;
    int text_a;
    int text_5;
    int ycalc_6;
    int e;
    int text_8;
    int text_7;
    int text_3;
    int the_text;

    load_backdrop(s_lastpit_pcx_0071c778, 4);
    draw_race_flag();
    text_colour = 10;
    LoadStringA(app_instance, 0x3b14, &text_buffer, 0xff);
    text_a = (int)&text_buffer;
    draw_centred_text(text_a, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x3b14, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_centred_text(the_text, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    text_b = (int)&text_buffer;
    draw_text(text_b, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_text(text_4, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    text_7 = (int)&text_buffer;
    draw_text(text_7, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    text_8 = (int)&text_buffer;
    draw_text(text_8, 0x263, 0x88, 0);
    text_colour = 0xb;
    the_record = &fastest_pit_times;
    text_colour = 0xb;
    for (the_row = 0; the_row < ((int)DAT_0069d23c + 0); the_row = the_row + 1) {
        e = the_row < 0xd ? 7 : 0x145;
        ycalc_6 = the_row < 0xd ? the_row << 4 : (the_row - 0xd) << 4;
        f = ycalc_6 + 0x98;
        sprintf(this_text, &DAT_0071c784, the_row + 1);
        draw_text(this_text, e, f, 0);
        draw_text(driver_name((int)*(short *)(the_record + 2)), e + 0x16, f, 0);
        draw_text(&team_names +
            (unsigned int)teams[*(short *)(the_record + 4)].name * 0x14,
            e + 0x87, f, 0);
        sprintf(this_text, s__d__d_0071c788, (int)*(short *)(the_record + 10), (int)*(short *)(the_record + 0xc));
        draw_text(this_text, e + 0xdf, f, 0);
        sprintf(this_text, &DAT_0071c790, (int)*(short *)(the_record + 0xe));
        draw_text(this_text, e + 0x11f, f, 0);
        the_record = the_record + 0x1a;
    }

row_done:
    ;
}
