// MATCH: exact
// Oracle function at virtual address 0x004d04d0.

#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern char DAT_0069def0[];
extern char DAT_0069def6[];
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
extern int FUN_004cff40();
extern int FUN_004d0030();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strcpy();

void draw_buy_parts_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int local_208;
        int local_204;
        int local_200;
        int local_1fc;
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        int local_1e0;
        int local_1dc;
        int local_1d8;
        int local_1d4;
        int local_1d0;
        int local_1cc;
        char local_1c8[452];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1d0 = 0x26;
    _f.local_1d4 = 0x50;
    _f.local_1cc = current_year;
    _f.local_1e0 = season_number;
    _f.local_4 = 0;
    draw_page_background(0x51);
    for (_f.local_1e8 = 0; _f.local_1e8 < 4; _f.local_1e8++) {
        if ((unsigned int)teams[player_team].cash > _f.local_4) {
            _f.local_4 += FUN_004cff40(player_team, _f.local_1e8);
        }
    }
    _f.local_1ec = 0;
    for (_f.local_1e8 = 0; _f.local_1e8 < 3; _f.local_1e8++) {
        if (chassis[player_team][_f.local_1e8].season_built < _f.local_1e0) {
            _f.local_1ec++;
        }
    }
    if (_f.local_4 == 0) {
        _f.local_1d8 = 0;
    }
    else {
        _f.local_1d8 = (unsigned int)teams[player_team].cash / _f.local_4;
    }
    _f.local_1d8 = _f.local_1ec < _f.local_1d8 ? _f.local_1ec : _f.local_1d8;
    text_colour = 0xb;
    if (*(int *)(DAT_0069def6 + (teams[player_team].engine << 5)) == 0) {
        LoadStringA(app_instance, 0x26e7, (int)text_buffer, 0xff);
        _f.local_1f0 = (int)text_buffer;
        draw_text(_f.local_1f0, 0x24, 0x3f, 4);
    }
    else {
        LoadStringA(app_instance, 0x26e6, (int)text_buffer, 0xff);
        _f.local_1f4 = (int)text_buffer;
        draw_text(_f.local_1f4, 0x24, 0x3f, 4);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x270a, (int)text_buffer, 0xff);
    _f.local_1f8 = (int)text_buffer;
    sprintf((int)_f.local_1c8, _f.local_1f8);
    draw_text((int)_f.local_1c8, _f.local_1d0, 0x52, 0);
    _f.local_1d4 = 0x8f;
    for (_f.local_1e8 = 0; _f.local_1e8 < 3; _f.local_1e8++) {
        text_colour = 0xb;
        if ((chassis[player_team][_f.local_1e8].season_built < _f.local_1e0 && teams[player_team].chassis_percent >= 0x64) || chassis[player_team][_f.local_1e8].season_built == -1) {
            text_colour = 0xe0;
        }
        if (chassis[player_team][_f.local_1e8].season_built >= 0) {
            LoadStringA(app_instance, 0x26ea, (int)text_buffer, 0xff);
            _f.local_1fc = (int)text_buffer;
            sprintf((int)_f.local_1c8, _f.local_1fc, chassis[player_team][_f.local_1e8].season_built + 0x7cc);
        }
        else {
            LoadStringA(app_instance, 0x26ec, (int)text_buffer, 0xff);
            _f.local_200 = (int)text_buffer;
            strcpy((int)_f.local_1c8, _f.local_200);
        }
        draw_text((int)_f.local_1c8, 0xaa, _f.local_1d4 + 5, 0);
        text_colour = 0xb;
        if (chassis[player_team][_f.local_1e8].engine_fitted != 0) {
            trim_name((int)(engine_names + *(char *)(DAT_0069def0 + (teams[player_team].engine << 5)) * 0x14), (int)_f.local_1c8);
            strcat((int)_f.local_1c8, (int)DAT_00719a04);
            LoadStringA(app_instance, 0x1770, (int)text_buffer, 0xff);
            _f.local_204 = (int)text_buffer;
            strcat((int)_f.local_1c8, _f.local_204);
        }
        else {
            LoadStringA(app_instance, 0x26eb, (int)text_buffer, 0xff);
            _f.local_208 = (int)text_buffer;
            strcpy((int)_f.local_1c8, _f.local_208);
            text_colour = 0xe0;
        }
        draw_text((int)_f.local_1c8, 0xaa, _f.local_1d4 + 0x26, 0);
        draw_picture(0, 0x28, _f.local_1d4 + 0xa, 0x80, 0x1e, graphics_buffer);
        _f.local_1d4 += 0x48;
    }
    if (teams[player_team].chassis_percent >= 0x64) {
        _f.local_1e4 = _f.local_1e0;
    }
    else {
        _f.local_1e4 = teams[player_team].chassis_year - 0x7cc;
    }
    text_colour = 0x64;
    _f.local_1d4 = 0x15e;
    LoadStringA(app_instance, 0x26f7, (int)text_buffer, 0xff);
    _f.local_20c = (int)text_buffer;
    _f.local_1d0 = draw_text(_f.local_20c, 0x28, _f.local_1d4, 0) + 5;
    _f.local_1dc = FUN_004d0030(player_team, 1);
    LoadStringA(app_instance, 0x26f4, (int)text_buffer, 0xff);
    _f.local_210 = (int)text_buffer;
    sprintf((int)_f.local_1c8, _f.local_210, _f.local_1e4 + 0x7cc, money_text(_f.local_1dc));
    draw_text((int)_f.local_1c8, _f.local_1d0, _f.local_1d4, 0);
    _f.local_1dc = *(int *)(DAT_0069def6 + (teams[player_team].engine << 5));
    if (_f.local_1dc == 0) {
        LoadStringA(app_instance, 0x26f6, (int)text_buffer, 0xff);
        _f.local_214 = (int)text_buffer;
        sprintf((int)_f.local_1c8, _f.local_214);
    }
    else {
        LoadStringA(app_instance, 0x26f5, (int)text_buffer, 0xff);
        _f.local_218 = (int)text_buffer;
        sprintf((int)_f.local_1c8, _f.local_218, money_text(_f.local_1dc));
    }
    draw_text((int)_f.local_1c8, _f.local_1d0, _f.local_1d4 + 0x10, 0);
}
