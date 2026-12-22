// MATCH: exact
// Oracle function at virtual address 0x0047d490.

#include "team.h"

extern int page_choice_3;
extern unsigned char races_in_season;
extern short race_index;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_007186a0[];
extern char DAT_007186a4[];
extern char DAT_007186a8[];
extern char DAT_007186ac[];
extern int draw_text();
extern int show_area();
extern int draw_money();
extern int prefixed_money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_goods_details(int redraw)
{
    int text_6;
    int text_5;
    int text_4;
    int text_3;
    int the_text;
    int text_2;
    int text;
    int this_format;
    int format;
    int y_3;
    int x_3;
    char this_text[100];
    int c;
    int amount;

    c = 0;
    amount = 0;
    y_3 = 0x11c;
    return;
    text_colour = 0xdc;
    if (teams[player_team].goods_state[page_choice_3] == 0x1a) {
        LoadStringA(app_instance, 0x1fa8, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)this_text, format, prefixed_money_text((int)DAT_007186a0, teams[player_team].goods_value[page_choice_3]));
        y_3 += 0x10;
        draw_text((int)this_text, 0x137, y_3, 0);
        LoadStringA(app_instance, 0x1faf, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)this_text, this_format, teams[player_team].goods_races[page_choice_3], teams[player_team].goods_races_left[page_choice_3]);
        y_3 += 0x1e;
        draw_text((int)this_text, 0x137, y_3, 0);
    }
    else {
        text_colour = 0xdc;
        y_3 += 0x10;
        LoadStringA(app_instance, 0x18cb, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        draw_text(text, 0x137, y_3, 0);
        text_colour = 0xb;
        y_3 += 0x10;
        x_3 = draw_money((int)DAT_007186a4, teams[player_team].goods_value[page_choice_3], 0x137, y_3, 0);
        text_colour = 0xdc;
        if (teams[player_team].goods_races[page_choice_3] == 1) {
            LoadStringA(app_instance, 0x18cc, (int)text_buffer, 0xff);
            text_2 = (int)text_buffer;
            draw_text(text_2, x_3, y_3, 0);
        }
        else {
            LoadStringA(app_instance, 0x18cd, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            draw_text(the_text, x_3, y_3, 0);
            text_colour = 0xb;
            sprintf((int)this_text, (int)DAT_007186a8, teams[player_team].goods_races[page_choice_3]);
            y_3 += 0x10;
            x_3 = draw_text((int)this_text, 0x137, y_3, 0);
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x18ce, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            draw_text(text_3, x_3, y_3, 0);
        }
    }
    y_3 = 0x14c;
    for (; c < 0x14; c++) {
        if (teams[player_team].goods_state[c] < 0x1a && teams[player_team].goods_races_left[c] + race_index < races_in_season) {
            amount += (int)((unsigned int)teams[player_team].goods_value[c] / teams[player_team].goods_races[c] * teams[player_team].goods_races_left[c]);
        }
    }
    text_colour = 0x64;
    y_3 += 0x10;
    LoadStringA(app_instance, 0x18cf, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_text(text_4, 0x137, y_3, 0);
    text_colour = 0xb;
    y_3 += 0x10;
    x_3 = draw_money((int)DAT_007186ac, amount, 0x137, y_3, 0);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x18d0, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_text(text_5, x_3, y_3, 0);
    y_3 += 0x10;
    LoadStringA(app_instance, 0x18d1, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    draw_text(text_6, 0x137, y_3, 0);
    if (redraw != 0) {
        show_area(0x137, 0x12c, 0xaa, 0x5c);
    }
}
