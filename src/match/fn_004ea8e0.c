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
extern unsigned char invented_names;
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
int draw_text(int text, int x, int y, int font);
int draw_page_background(char background);
int winning_team_points(int place);
int winning_driver_points(int place);
int dim_control(int control, int redraw);
int sprintf();

void draw_past_winners_page(void)
{
    int pointer_9;
    int text_6;
    int text_5;
    int text_4;
    int text_3;
    int text_2;
    int the_text;
    int the_bytevalue;
    int i;
    int this_index;
    int the_rows;
    char this_text[152];

    this_index = page_choice_1;
    i = 0x6a;
    the_rows = 0;
    draw_page_background(0x3c);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1bc3, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x43, 0x59, 0);
    LoadStringA(app_instance, 0x102f, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 0x6b, 0x59, 0);
    LoadStringA(app_instance, 0x1bc4, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0xf0, 0x59, 0);
    LoadStringA(app_instance, 0x102e, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_text(text_4, 0x106, 0x59, 0);
    LoadStringA(app_instance, 0x1bc5, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, 0x1ab, 0x59, 0);
    LoadStringA(app_instance, 0x1bc4, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, 0x22f, 0x59, 0);
    while ((int)(unsigned int)season_number > this_index && the_rows < 0x10) {
        the_bytevalue = (unsigned int)(unsigned char)(&DAT_00716132)[this_index];
        if ((unsigned int)teams[the_bytevalue].control == 1) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        sprintf(this_text, &DAT_0071b108, this_index + 0x7cc);
        draw_text((int)this_text, 0x43, i, 0);
        sprintf(this_text, &DAT_0071b10c, (int)(&team_names + the_bytevalue * 0x14));
        draw_text((int)this_text, 0x6b, i, 0);
        sprintf(this_text, &DAT_0071b110, winning_team_points(this_index));
        draw_text((int)this_text, 0xee, i, 0);
        the_bytevalue = (unsigned int)(unsigned char)(&DAT_007161d2)[this_index];
        if ((unsigned int)teams[the_bytevalue].control == 1) {
            text_colour = 0xdc;
        }
        else {
            text_colour = 0xb;
        }
        if ((char)(&DAT_007161aa)[this_index] >= 0) {
            pointer_9 = (int)(&driver_names + (char)(&DAT_007161aa)[this_index] * 0x15);
        }
        else {
            pointer_9 = (int)(&invented_names + (-(char)(&DAT_007161aa)[this_index] - 1) * 0x14);
        }
        sprintf(this_text, &DAT_0071b114, pointer_9);
        draw_text((int)this_text, 0x106, i, 0);
        sprintf(this_text, &DAT_0071b118, (int)(&team_names + the_bytevalue * 0x14));
        draw_text((int)this_text, 0x1ab, i, 0);
        sprintf(this_text, &DAT_0071b11c, winning_driver_points(this_index));
        draw_text((int)this_text, 0x22d, i, 0);
        i = i + 0x10;
        this_index = this_index + 1;
        the_rows = the_rows + 1;
    }
    if ((int)(unsigned int)season_number >= 0x10 && (int)(unsigned int)season_number - 1 <= this_index) {
        dim_control(2, 0);
    }
}
