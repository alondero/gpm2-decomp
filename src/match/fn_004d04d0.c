// MATCH: exact
// Oracle function at virtual address 0x004d04d0.

#include "engine.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_0;
extern int unused_1;
extern char engine_names[];
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern short current_year;
extern char DAT_00719a04[];
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int trim_name();
extern int money_text();
extern int chassis_cost();
extern int chassis_order_cost();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strcpy();

void draw_buy_parts_page(void)
{
    int format_2;
    int format_a;
    int format_p;
    int text_6;
    int text_5;
    int text_4;
    int text_3;
    int format_m;
    int format_l;
    int text_2;
    int the_text;
    int count_o;
    int seat_k;
    int season_c;
    int season_3;
    int amount_4;
    int local_1;
    int y;
    int x;
    int local_1cc;
    char trimmed_2[452];
    int local_8;

    x = 0x26;
    y = 0x50;
    local_1cc = current_year;
    season_3 = season_number;
    local_8 = 0;
    draw_page_background(0x51);
    for (seat_k = 0; seat_k < 4; seat_k++) {
        if ((unsigned int)teams[player_team].cash > local_8) {
            local_8 += chassis_cost(player_team, seat_k);
        }
    }
    count_o = 0;
    for (seat_k = 0; seat_k < 3; seat_k++) {
        if (chassis[player_team][seat_k].season_built < season_3) {
            count_o++;
        }
    }
    if (local_8 == 0) {
        local_1 = 0;
    }
    else {
        local_1 = (unsigned int)teams[player_team].cash / local_8;
    }
    local_1 = count_o < local_1 ? count_o : local_1;
    text_colour = 0xb;
    if (engines[teams[player_team].engine].price == 0) {
        LoadStringA(app_instance, 0x26e7, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        draw_text(the_text, 0x24, 0x3f, 4);
    }
    else {
        LoadStringA(app_instance, 0x26e6, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        draw_text(text_2, 0x24, 0x3f, 4);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x270a, (int)text_buffer, 0xff);
    format_l = (int)text_buffer;
    sprintf((int)trimmed_2, format_l);
    draw_text((int)trimmed_2, x, 0x52, 0);
    y = 0x8f;
    for (seat_k = 0; seat_k < 3; seat_k++) {
        text_colour = 0xb;
        if ((chassis[player_team][seat_k].season_built < season_3 && teams[player_team].chassis_percent >= 0x64) || chassis[player_team][seat_k].season_built == -1) {
            text_colour = 0xe0;
        }
        if (chassis[player_team][seat_k].season_built >= 0) {
            LoadStringA(app_instance, 0x26ea, (int)text_buffer, 0xff);
            format_m = (int)text_buffer;
            sprintf((int)trimmed_2, format_m, chassis[player_team][seat_k].season_built + 0x7cc);
        }
        else {
            LoadStringA(app_instance, 0x26ec, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            strcpy((int)trimmed_2, text_3);
        }
        draw_text((int)trimmed_2, 0xaa, y + 5, 0);
        text_colour = 0xb;
        if (chassis[player_team][seat_k].engine_fitted != 0) {
            trim_name((int)(engine_names + engines[teams[player_team].engine].name * 0x14), (int)trimmed_2);
            strcat((int)trimmed_2, (int)DAT_00719a04);
            LoadStringA(app_instance, 0x1770, (int)text_buffer, 0xff);
            text_4 = (int)text_buffer;
            strcat((int)trimmed_2, text_4);
        }
        else {
            LoadStringA(app_instance, 0x26eb, (int)text_buffer, 0xff);
            text_5 = (int)text_buffer;
            strcpy((int)trimmed_2, text_5);
            text_colour = 0xe0;
        }
        draw_text((int)trimmed_2, 0xaa, y + 0x26, 0);
        draw_picture(0, 0x28, y + 0xa, 0x80, 0x1e, graphics_buffer);
        y += 0x48;
    }
    if (teams[player_team].chassis_percent >= 0x64) {
        season_c = season_3;
    }
    else {
        season_c = teams[player_team].chassis_year - 0x7cc;
    }
    text_colour = 0x64;
    y = 0x15e;
    LoadStringA(app_instance, 0x26f7, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    x = draw_text(text_6, 0x28, y, 0) + 5;
    amount_4 = chassis_order_cost(player_team, 1);
    LoadStringA(app_instance, 0x26f4, (int)text_buffer, 0xff);
    format_p = (int)text_buffer;
    sprintf((int)trimmed_2, format_p, season_c + 0x7cc, money_text(amount_4));
    draw_text((int)trimmed_2, x, y, 0);
    amount_4 = engines[teams[player_team].engine].price;
    if (amount_4 == 0) {
        LoadStringA(app_instance, 0x26f6, (int)text_buffer, 0xff);
        format_a = (int)text_buffer;
        sprintf((int)trimmed_2, format_a);
    }
    else {
        LoadStringA(app_instance, 0x26f5, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)trimmed_2, format_2, money_text(amount_4));
    }
    draw_text((int)trimmed_2, x, y + 0x10, 0);
}
