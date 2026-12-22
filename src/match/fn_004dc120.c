// MATCH: exact
// Oracle function at virtual address 0x004dc120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "team.h"

extern unsigned int page_choice_3;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a898;
extern unsigned char DAT_0071a89c;
extern unsigned char *manager_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_commercial_manager(int team);
char * trim_name(char *name, char *trimmed);
int goods_name(int goods, char *text);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_merchandise_mail(int team)
{
    int format_2;
    int this_format;
    int format_6;
    int format;
    int the_cache100f;
    int this_text;
    int the_cache100e;
    int the_cacheinitial;
    unsigned char temp1_8[32];
    char unused_14[68];
    int ptr_2;
    int row_2;
    unsigned char the_temp2[100];
    char text_9[252];

    row_2 = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    the_cacheinitial = (int)&text_buffer;
    sprintf(text_9, the_cacheinitial, trim_name((&manager_names)[teams[team].manager], temp1_8));
    draw_text(text_9, 0x78, row_2, 0);
    row_2 = row_2 + 0x10;
    switch ((unsigned int)mail[team][page_choice_3].values[0]) {
    case 0:
    case 1:
        if (mail[team][page_choice_3].values[0] == 1) {
            LoadStringA(app_instance, 0x100e, &text_buffer, 0xff);
            the_cache100e = (int)&text_buffer;
            draw_text(the_cache100e, 0x78, 100, 0);
        }
        else {
            LoadStringA(app_instance, 0x2411, &text_buffer, 0xff);
            this_text = (int)&text_buffer;
            draw_text(this_text, 0x78, 100, 0);
        }
        goods_name(mail[team][page_choice_3].values[1], the_temp2);
        LoadStringA(app_instance, 0x100f, &text_buffer, 0xff);
        the_cache100f = (int)&text_buffer;
        sprintf(text_9, the_cache100f, the_temp2);
        row_2 = row_2 + 0x10;
        draw_text(text_9, 0x78, row_2, 0);
        LoadStringA(app_instance, 0x1010, &text_buffer, 0xff);
        format = (int)&text_buffer;
        sprintf(text_9, format,
            mail[team][page_choice_3].values[3]);
        row_2 = row_2 + 0x10;
        draw_text(text_9, 0x78, row_2, 0);
        if (mail[team][page_choice_3].values[0] == 1) {
            LoadStringA(app_instance, 0x1011, &text_buffer, 0xff);
            format_6 = (int)&text_buffer;
            sprintf(text_9, format_6,
                prefixed_money_text(&DAT_0071a898,
                mail[team][page_choice_3].values[2]));
        }
        else {
            LoadStringA(app_instance, 0x1015, &text_buffer, 0xff);
            this_format = (int)&text_buffer;
            sprintf(text_9, this_format,
                prefixed_money_text(&DAT_0071a89c,
                mail[team][page_choice_3].values[2]));
        }
        row_2 = row_2 + 0x10;
        draw_text(text_9, 0x78, row_2, 0);
        ptr_2 = (int)(&commercial_manager_names + find_commercial_manager(team) * 0x14);
        LoadStringA(app_instance, 0x1012, &text_buffer, 0xff);
        format_2 = (int)&text_buffer;
        sprintf(text_9, format_2, ptr_2);
        draw_text(text_9, 0x78, 0x57, 0);
        row_2 = row_2 + 0x20;
        break;
    }
    draw_coloured_panel_text(ptr_2, 0x122, row_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(ptr_2, 0x122, row_2 + 0x32, 0);
}
