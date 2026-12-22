// MATCH: exact
// Oracle function at virtual address 0x004ea8e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char season_number;
extern unsigned char driver_names;
extern unsigned char DAT_006b3940;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_00716132;
extern unsigned char DAT_007161aa;
extern unsigned char DAT_007161d2;
extern unsigned char DAT_0071b108;
extern unsigned char DAT_0071b10c;
extern unsigned char DAT_0071b110;
extern unsigned char DAT_0071b114;
extern unsigned char DAT_0071b118;
extern unsigned char DAT_0071b11c;
int draw_text(int param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int FUN_00411240(int param_1);
int FUN_00411290(int param_1);
int dim_control(int param_1, int param_2);
int sprintf();

void draw_past_winners_page(void)
{
    struct {
        int pointer;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int bytevalue;
        int y;
        int index;
        int rows;
        char text[152];
    } f;

    f.index = page_choice_1;
    f.y = 0x6a;
    f.rows = 0;
    draw_page_background(0x3c);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1bc3, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    draw_text(f.cache1, 0x43, 0x59, 0);
    LoadStringA(app_instance, 0x102f, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_text(f.cache2, 0x6b, 0x59, 0);
    LoadStringA(app_instance, 0x1bc4, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    draw_text(f.cache3, 0xf0, 0x59, 0);
    LoadStringA(app_instance, 0x102e, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    draw_text(f.cache4, 0x106, 0x59, 0);
    LoadStringA(app_instance, 0x1bc5, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    draw_text(f.cache5, 0x1ab, 0x59, 0);
    LoadStringA(app_instance, 0x1bc4, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    draw_text(f.cache6, 0x22f, 0x59, 0);
    while ((int)(unsigned int)season_number > f.index && f.rows < 0x10) {
        f.bytevalue = (unsigned int)(unsigned char)(&DAT_00716132)[f.index];
        if ((unsigned int)teams[f.bytevalue].control == 1) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        sprintf(f.text, &DAT_0071b108, f.index + 0x7cc);
        draw_text((int)f.text, 0x43, f.y, 0);
        sprintf(f.text, &DAT_0071b10c, (int)(&team_names + f.bytevalue * 0x14));
        draw_text((int)f.text, 0x6b, f.y, 0);
        sprintf(f.text, &DAT_0071b110, FUN_00411240(f.index));
        draw_text((int)f.text, 0xee, f.y, 0);
        f.bytevalue = (unsigned int)(unsigned char)(&DAT_007161d2)[f.index];
        if ((unsigned int)teams[f.bytevalue].control == 1) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        if ((char)(&DAT_007161aa)[f.index] >= 0) {
            f.pointer = (int)(&driver_names + (char)(&DAT_007161aa)[f.index] * 0x15);
        }
        else {
            f.pointer = (int)(&DAT_006b3940 + (-(char)(&DAT_007161aa)[f.index] - 1) * 0x14);
        }
        sprintf(f.text, &DAT_0071b114, f.pointer);
        draw_text((int)f.text, 0x106, f.y, 0);
        sprintf(f.text, &DAT_0071b118, (int)(&team_names + f.bytevalue * 0x14));
        draw_text((int)f.text, 0x1ab, f.y, 0);
        sprintf(f.text, &DAT_0071b11c, FUN_00411290(f.index));
        draw_text((int)f.text, 0x22d, f.y, 0);
        f.y = f.y + 0x10;
        f.index = f.index + 1;
        f.rows = f.rows + 1;
    }
    if ((int)(unsigned int)season_number >= 0x10 && (int)(unsigned int)season_number - 1 <= f.index) {
        dim_control(2, 0);
    }
}
