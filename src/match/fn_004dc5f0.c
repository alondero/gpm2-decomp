// MATCH: exact
// Oracle function at virtual address 0x004dc5f0.

#include "team.h"

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern char DAT_0071a8a0[];
extern char DAT_0071a8a4[];
extern char DAT_0071a8a8[];
extern char DAT_0071a8ac[];
extern char DAT_0071a8b0[];
extern char DAT_0071a8b4[];
extern char DAT_0071a8b8[];
extern char DAT_0071a8bc[];
extern char manager_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
extern int trim_name();
extern int prefixed_money_text();
extern int prefixed_money_text_2();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_bank_mail(int team)
{
    int local_7;
    int text_8;
    int format_b;
    int format_2;
    int format_a;
    int text_2;
    int local_1;
    int this_format;
    int format;
    int format_6;
    int this_text;
    int the_format;
    char trimmed_2[32];
    int text_i;
    int p;
    char text_9[200];

    p = 0x7c;
    LoadStringA(app_instance, 0xfe8, (int)text_buffer, 0xff);
    the_format = (int)text_buffer;
    sprintf((int)text_9, the_format, trim_name(*(int *)(manager_names + teams[team].manager * 4), (int)trimmed_2));
    draw_text((int)text_9, 0x78, p, 0);
    p += 0x10;
    switch (((int (*)[735])(DAT_005beb92 + page_choice_3 * 0x2a))[team][0]) {
    case 0x14:
        LoadStringA(app_instance, 0x229e, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        draw_text(this_text, 0x78, 0x64, 0);
        if ((unsigned int)teams[team].loan_races_left < 0x20) {
            LoadStringA(app_instance, 0x229f, (int)text_buffer, 0xff);
            format_6 = (int)text_buffer;
            sprintf((int)text_9, format_6, prefixed_money_text((int)DAT_0071a8a0, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
        }
        else {
            LoadStringA(app_instance, 0x22a0, (int)text_buffer, 0xff);
            format = (int)text_buffer;
            sprintf((int)text_9, format, prefixed_money_text((int)DAT_0071a8a4, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
        }
        LoadStringA(app_instance, 0x22a1, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_9, this_format, prefixed_money_text((int)DAT_0071a8ac, ((int (*)[735])(DAT_005beb9a + page_choice_3 * 0x2a))[team][0]), ((int (*)[735])(DAT_005beb9e + page_choice_3 * 0x2a))[team][0], prefixed_money_text_2((int)DAT_0071a8a8, ((int (*)[735])(DAT_005beba2 + page_choice_3 * 0x2a))[team][0]));
        p += 0x10;
        draw_text((int)text_9, 0x78, p, 0);
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        text_i = (int)text_buffer;
        LoadStringA(app_instance, 0x22a2, (int)title_buffer, 0xff);
        local_1 = (int)title_buffer;
        sprintf((int)text_9, local_1, text_i);
        draw_text((int)text_9, 0x78, 0x57, 0);
        break;
    case 0x15:
        LoadStringA(app_instance, 0x22a3, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        draw_text(text_2, 0x78, 0x64, 0);
        if ((unsigned int)teams[team].loan_races_left > 0) {
            LoadStringA(app_instance, 0x22a4, (int)text_buffer, 0xff);
            format_a = (int)text_buffer;
            sprintf((int)text_9, format_a, prefixed_money_text((int)DAT_0071a8b0, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
            LoadStringA(app_instance, 0x22a5, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)text_9, format_2, prefixed_money_text((int)DAT_0071a8b8, ((int (*)[735])(DAT_005beb9a + page_choice_3 * 0x2a))[team][0]), ((int (*)[735])(DAT_005beba2 + page_choice_3 * 0x2a))[team][0], prefixed_money_text_2((int)DAT_0071a8b4, ((int (*)[735])(DAT_005beb9e + page_choice_3 * 0x2a))[team][0]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
        }
        else {
            LoadStringA(app_instance, 0x22a6, (int)text_buffer, 0xff);
            format_b = (int)text_buffer;
            sprintf((int)text_9, format_b, prefixed_money_text((int)DAT_0071a8bc, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            p += 0x10;
            draw_text((int)text_9, 0x78, p, 0);
            p += 0x10;
            LoadStringA(app_instance, 0x22a7, (int)text_buffer, 0xff);
            text_8 = (int)text_buffer;
            draw_text(text_8, 0x78, p, 0);
        }
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        text_i = (int)text_buffer;
        LoadStringA(app_instance, 0x22a2, (int)title_buffer, 0xff);
        local_7 = (int)title_buffer;
        sprintf((int)text_9, local_7, text_i);
        draw_text((int)text_9, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(text_i, 0x122, p + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(text_i, 0x122, p + 0x32, 0);
}
