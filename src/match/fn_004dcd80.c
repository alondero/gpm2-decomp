// MATCH: exact
// Oracle function at virtual address 0x004dcd80.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern char DAT_006dfa30[];
extern char title_buffer[];
extern int app_instance;
extern char security_adviser_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_security_mail(int team)
{
    int format_2;
    int text_7;
    int text_6;
    int text_5;
    int text_4;
    int format_l;
    int text_2;
    int the_text;
    int this_format;
    int text;
    int format_6;
    int format;
    int text_l;
    int this_text;
    int title_a;
    int c;
    char text_10[200];
    int p;

    c = 0x8c;
    switch (*(int *)(DAT_005beb92 + team * 0xb7c + page_choice_3 * 0x2a)) {
    case 2:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        draw_text(this_text, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x238d, (int)text_buffer, 0xff);
        text_l = (int)text_buffer;
        draw_text(text_l, 0x78, c, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_10, format, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) * 0x24));
        c += 0x10;
        p = draw_text((int)text_10, 0x78, c, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        format_6 = (int)text_buffer;
        sprintf((int)text_10, format_6, title_a);
        draw_text((int)text_10, 0x78, 0x57, 0);
        break;
    case 0:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        draw_text(text, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22a8, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_10, this_format, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) * 0x24));
        p = draw_text((int)text_10, 0x78, c, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        draw_text(the_text, p, c, 0);
        c += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        draw_text(text_2, 0x78, c, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        format_l = (int)text_buffer;
        sprintf((int)text_10, format_l, title_a);
        draw_text((int)text_10, 0x78, 0x57, 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        draw_text(text_4, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x1019, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        draw_text(text_5, 0x78, c - 0x10, 0);
        c += 0x10;
        LoadStringA(app_instance, 0x101a, (int)text_buffer, 0xff);
        text_6 = (int)text_buffer;
        draw_text(text_6, 0x78, c, 0);
        c += 0x10;
        LoadStringA(app_instance, 0x101b, (int)text_buffer, 0xff);
        text_7 = (int)text_buffer;
        draw_text(text_7, 0x78, c, 0);
        title_a = *(int *)(security_adviser_names + teams[team].security_adviser * 4);
        LoadStringA(app_instance, 0x101c, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text_10, format_2, title_a);
        draw_text((int)text_10, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(title_a, 0x122, c + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(title_a, 0x122, c + 0x32, 0);
}
