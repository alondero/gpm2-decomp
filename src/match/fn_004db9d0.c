// MATCH: exact
// Oracle function at virtual address 0x004db9d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "track.h"
#include "team.h"

extern int unused_0;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a894;
extern unsigned char *manager_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_prize_money_mail(int team)
{
    int text_3;
    int text_2;
    int the_text;
    int this_format;
    int format;
    int this_text;
    int text_i;
    int format_3;
    unsigned char trimmed_2[52];
    int p;
    char text_9[200];

    p = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    format_3 = (int)&text_buffer;
    sprintf(text_9, format_3,
        trim_name((&manager_names)[teams[team].manager],
        trimmed_2));
    draw_text(text_9, 0x78, p, 0);
    p = p + 0x10;
    LoadStringA(app_instance, 0xfe6, &text_buffer, 0xff);
    text_i = (int)&text_buffer;
    draw_text(text_i, 0x78, 100, 0);
    LoadStringA(app_instance, 0xfe7, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_text(this_text, 0x78, 0x57, 0);
    LoadStringA(app_instance, 0xfe9, &text_buffer, 0xff);
    format = (int)&text_buffer;
    sprintf(text_9, format,
        prefixed_money_text(&DAT_0071a894,
        mail[team][page_choice_3].values[0]));
    p = p + 0x10;
    draw_text(text_9, 0x78, p, 0);
    LoadStringA(app_instance, 0xfea, &text_buffer, 0xff);
    this_format = (int)&text_buffer;
    sprintf(text_9, this_format,
        tracks[mail[team][page_choice_3].values[1]].name);
    p = p + 0x10;
    draw_text(text_9, 0x78, p, 0);
    LoadStringA(app_instance, 0xfec, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_coloured_panel_text(the_text, 0x122, p + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xfec, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 0x122, p + 0x32, 0);
    p = p + 0x40;
    LoadStringA(app_instance, 0xfed, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0x78, p, 0);
}
