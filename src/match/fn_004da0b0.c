// MATCH: exact
// Oracle function at virtual address 0x004da0b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_005beb9e;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a88c;
extern unsigned char *sponsor_names;
extern unsigned char *manager_names;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_sponsor_mail(int team)
{
    char text_9[252];
    int text_2;
    int this_format;
    int this_text;
    int format_2;
    int format;
    int row_2;
    unsigned char this_temp[32];

    row_2 = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    format = (int)&text_buffer;
    sprintf(text_9, format, trim_name((&manager_names)[teams[team].manager], this_temp));
    draw_text(text_9, 0x78, row_2, 0);
    row_2 = row_2 + 0x10;
    LoadStringA(app_instance, 0xbea, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_text(this_text, 0x78, 100, 0);
    LoadStringA(app_instance, 0xbeb, &text_buffer, 0xff);
    this_format = (int)&text_buffer;
    sprintf(text_9, this_format,
        (&sponsor_names)
        [mail[team][page_choice_3].values[0]]);
    draw_text(text_9, 0x78, 0x57, 0);
    row_2 = row_2 + 0x10;
    LoadStringA(app_instance, 0xbec, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 0x78, row_2, 0);
    LoadStringA(app_instance, 0xbed, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(text_9, format_2,
        prefixed_money_text(&DAT_0071a88c,
        mail[team][page_choice_3].values[2]),
        (unsigned int)*(unsigned short *)(&DAT_005beb9e + page_choice_3 * 0x2a + team * 0xb7c));
    row_2 = row_2 + 0x10;
    draw_text(text_9, 0x78, row_2, 0);
    row_2 = row_2 + 0x10;
    draw_coloured_panel_text((&PTR_s_Roger_Entwhistle_0071e588)
        [mail[team][page_choice_3].values[0]], 0x122, row_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&PTR_s_Roger_Entwhistle_0071e588)
        [mail[team][page_choice_3].values[0]], 0x122,
        row_2 + 0x32, 0);
}
