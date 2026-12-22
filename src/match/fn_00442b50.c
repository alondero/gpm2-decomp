// MATCH: exact
// Oracle function at virtual address 0x00442b50.

#include "track.h"

extern short page_context;
extern unsigned char DAT_006973d8;
extern char season_tracks[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_007168d8[];
extern char DAT_007171a0[];
extern char DAT_007171a8[];
extern char DAT_007171b8[];
extern char DAT_007171c0[];
extern char DAT_007171c8[];
extern char DAT_007171cc[];
extern char DAT_007171d0[];
extern char DAT_007171d4[];
extern char country_names[];
extern int FUN_00443160();
extern int FUN_00443340();
extern int show_area();
extern int FUN_004a6290();
extern int prefixed_money_text();
extern int FUN_004a6420();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void FUN_00442b50(int redraw)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int amount;
        int y;
        int i;
        int amount_2;
        int local_90;
        int local_8c;
        int track;
        char text_5[132];
    } _f;
#pragma pack(pop)

    _f.track = DAT_006973d8;
    _f.local_8c = _f.track % 5 * 0x51 + 0x21;
    _f.local_90 = (_f.track / 5 & 3) * 0x64 + 0x32;
    _f.amount_2 = 0;
    _f.y = 0x66;
    text_colour = 0xb;
    _f.y += 0x20;
    FUN_00443340((int)(tracks[_f.track].name), 0x1f4, _f.y, 0x6a, 0x700);
    _f.y += 0x20;
    FUN_00443340(*(int *)(country_names + tracks[_f.track].country * 4), 0x1f4, _f.y, 0x6a, 0x700);
    _f.y += 0x20;
    FUN_00443340((int)(tracks[_f.track].last_winner), 0x1f4, _f.y, 0x6a, 0x700);
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    if (strncmp((int)(tracks[_f.track].qualifying_record_driver), _f.text_4, 0xa) != 0) {
        sprintf((int)_f.text_5, "%.2d:%.2d:%.3d", tracks[_f.track].qualifying_record_minutes, tracks[_f.track].qualifying_record_seconds, tracks[_f.track].qualifying_record_fraction);
    }
    else {
        strcpy((int)_f.text_5, "----");
    }
    _f.y += 0x20;
    FUN_00443340((int)_f.text_5, 0x1f4, _f.y, 0x6a, 0x700);
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    if (strncmp((int)(tracks[_f.track].lap_record_driver), _f.text_3, 0xa) != 0) {
        _f.y += 0x10;
        FUN_00443340((int)(tracks[_f.track].qualifying_record_driver), 0x1f4, _f.y, 0x6a, 0x700);
    }
    else {
        _f.y += 0x10;
        FUN_00443340((int)DAT_007171a0, 0x1f4, _f.y, 0x6a, 0x700);
    }
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    if (strncmp((int)(tracks[_f.track].lap_record_driver), _f.text_2, 0xa) != 0) {
        sprintf((int)_f.text_5, (int)DAT_007171a8, tracks[_f.track].lap_record_minutes, tracks[_f.track].lap_record_seconds, tracks[_f.track].lap_record_fraction);
    }
    else {
        strcpy((int)_f.text_5, (int)DAT_007171b8);
    }
    _f.y += 0x20;
    FUN_00443340((int)_f.text_5, 0x1f4, _f.y, 0x6a, 0x700);
    LoadStringA(app_instance, 0x384, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    if (strncmp((int)(tracks[_f.track].lap_record_driver), _f.text, 0xa) != 0) {
        _f.y += 0x10;
        FUN_00443340((int)(tracks[_f.track].lap_record_driver), 0x1f4, _f.y, 0x6a, 0x700);
    }
    else {
        _f.y += 0x10;
        FUN_00443340((int)DAT_007171c0, 0x1f4, _f.y, 0x6a, 0x700);
    }
    if (page_context == 0) {
        for (_f.i = 0; _f.i < 0x10; _f.i++) {
            _f.amount_2 = (int)((unsigned int)(*(int *)(DAT_007168d8 + (((short *)season_tracks)[_f.i] << 2) + tracks[_f.track].country * 0x54)) + _f.amount_2);
        }
        _f.y += 0x30;
        FUN_004a6290((int)DAT_007171c8, _f.amount_2, 0x1f4, _f.y, 0x6a, 0x700);
    }
    else {
        _f.amount = FUN_00443160(player_team, DAT_006973d8);
        LoadStringA(app_instance, 0x129a, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_5, _f.format, prefixed_money_text((int)DAT_007171d0, _f.amount), FUN_004a6420((int)DAT_007171cc, 0x7d0));
        _f.y += 0x20;
        FUN_004a6290((int)DAT_007171d4, _f.amount, 0x1f4, _f.y, 0x6a, 0x700);
    }
    if (redraw != 0) {
        show_area(0x1d6, 0x37, 0x96, 0x172);
    }
}
