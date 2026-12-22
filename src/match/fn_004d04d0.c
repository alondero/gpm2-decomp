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
extern int FUN_004d0030();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strcpy();

void draw_buy_parts_page(void)
{
#pragma pack(push, 1)
    struct {
        int format;
        int format_2;
        int format_3;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int format_4;
        int format_5;
        int text_5;
        int text_6;
        int count;
        int seat;
        int season;
        int season_2;
        int amount;
        int local_1d8;
        int y;
        int x;
        int local_1cc;
        char trimmed[452];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x = 0x26;
    _f.y = 0x50;
    _f.local_1cc = current_year;
    _f.season_2 = season_number;
    _f.local_4 = 0;
    draw_page_background(0x51);
    for (_f.seat = 0; _f.seat < 4; _f.seat++) {
        if ((unsigned int)teams[player_team].cash > _f.local_4) {
            _f.local_4 += chassis_cost(player_team, _f.seat);
        }
    }
    _f.count = 0;
    for (_f.seat = 0; _f.seat < 3; _f.seat++) {
        if (chassis[player_team][_f.seat].season_built < _f.season_2) {
            _f.count++;
        }
    }
    if (_f.local_4 == 0) {
        _f.local_1d8 = 0;
    }
    else {
        _f.local_1d8 = (unsigned int)teams[player_team].cash / _f.local_4;
    }
    _f.local_1d8 = _f.count < _f.local_1d8 ? _f.count : _f.local_1d8;
    text_colour = 0xb;
    if (engines[teams[player_team].engine].price == 0) {
        LoadStringA(app_instance, 0x26e7, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        draw_text(_f.text_6, 0x24, 0x3f, 4);
    }
    else {
        LoadStringA(app_instance, 0x26e6, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        draw_text(_f.text_5, 0x24, 0x3f, 4);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x270a, (int)text_buffer, 0xff);
    _f.format_5 = (int)text_buffer;
    sprintf((int)_f.trimmed, _f.format_5);
    draw_text((int)_f.trimmed, _f.x, 0x52, 0);
    _f.y = 0x8f;
    for (_f.seat = 0; _f.seat < 3; _f.seat++) {
        text_colour = 0xb;
        if ((chassis[player_team][_f.seat].season_built < _f.season_2 && teams[player_team].chassis_percent >= 0x64) || chassis[player_team][_f.seat].season_built == -1) {
            text_colour = 0xe0;
        }
        if (chassis[player_team][_f.seat].season_built >= 0) {
            LoadStringA(app_instance, 0x26ea, (int)text_buffer, 0xff);
            _f.format_4 = (int)text_buffer;
            sprintf((int)_f.trimmed, _f.format_4, chassis[player_team][_f.seat].season_built + 0x7cc);
        }
        else {
            LoadStringA(app_instance, 0x26ec, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            strcpy((int)_f.trimmed, _f.text_4);
        }
        draw_text((int)_f.trimmed, 0xaa, _f.y + 5, 0);
        text_colour = 0xb;
        if (chassis[player_team][_f.seat].engine_fitted != 0) {
            trim_name((int)(engine_names + engines[teams[player_team].engine].name * 0x14), (int)_f.trimmed);
            strcat((int)_f.trimmed, (int)DAT_00719a04);
            LoadStringA(app_instance, 0x1770, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            strcat((int)_f.trimmed, _f.text_3);
        }
        else {
            LoadStringA(app_instance, 0x26eb, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            strcpy((int)_f.trimmed, _f.text_2);
            text_colour = 0xe0;
        }
        draw_text((int)_f.trimmed, 0xaa, _f.y + 0x26, 0);
        draw_picture(0, 0x28, _f.y + 0xa, 0x80, 0x1e, graphics_buffer);
        _f.y += 0x48;
    }
    if (teams[player_team].chassis_percent >= 0x64) {
        _f.season = _f.season_2;
    }
    else {
        _f.season = teams[player_team].chassis_year - 0x7cc;
    }
    text_colour = 0x64;
    _f.y = 0x15e;
    LoadStringA(app_instance, 0x26f7, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    _f.x = draw_text(_f.text, 0x28, _f.y, 0) + 5;
    _f.amount = FUN_004d0030(player_team, 1);
    LoadStringA(app_instance, 0x26f4, (int)text_buffer, 0xff);
    _f.format_3 = (int)text_buffer;
    sprintf((int)_f.trimmed, _f.format_3, _f.season + 0x7cc, money_text(_f.amount));
    draw_text((int)_f.trimmed, _f.x, _f.y, 0);
    _f.amount = engines[teams[player_team].engine].price;
    if (_f.amount == 0) {
        LoadStringA(app_instance, 0x26f6, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.trimmed, _f.format_2);
    }
    else {
        LoadStringA(app_instance, 0x26f5, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.trimmed, _f.format, money_text(_f.amount));
    }
    draw_text((int)_f.trimmed, _f.x, _f.y + 0x10, 0);
}
