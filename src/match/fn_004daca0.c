// MATCH: exact
// Oracle function at virtual address 0x004daca0.

#include "mail.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_004daca0(int team)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int format;
        int format_2;
        int format_3;
        int format_4;
        int format_5;
        int format_6;
        int format_7;
        int text_5;
        int text_6;
        int format_8;
        int text_7;
        int format_9;
        int format_10;
        int text_8;
        int format_11;
        int y;
        int x;
        int absence_races;
        char text_9[200];
    } _f;
#pragma pack(pop)

    _f.y = 0x68;
    LoadStringA(app_instance, 0xfaa, (int)text_buffer, 0xff);
    _f.format_11 = (int)text_buffer;
    sprintf((int)_f.text_9, _f.format_11);
    draw_text((int)_f.text_9, 0x78, 0x57, 0);
    _f.y += 0x10;
    LoadStringA(app_instance, 0xfab, (int)text_buffer, 0xff);
    _f.text_8 = (int)text_buffer;
    _f.x = draw_text(_f.text_8, 0x78, _f.y, 0);
    _f.y += 0x10;
    switch (mail[team][page_choice_3].values[1]) {
    case 0:
        LoadStringA(app_instance, 0xfc1, (int)text_buffer, 0xff);
        _f.format_10 = (int)text_buffer;
        sprintf((int)_f.text_9, _f.format_10, driver_name(mail[team][page_choice_3].values[0]));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_9, 0x78, _f.y, 0);
        _f.absence_races = (char)drivers[mail[team][page_choice_3].values[0]].absence_races;
        LoadStringA(app_instance, 0xfc2, (int)text_buffer, 0xff);
        _f.format_9 = (int)text_buffer;
        sprintf((int)_f.text_9, _f.format_9, _f.absence_races);
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_9, 0x78, _f.y, 0);
        break;
    default:
        if ((unsigned int)mail[team][page_choice_3].values[1] >= 0x64) {
            _f.y += 0x10;
            LoadStringA(app_instance, 0xc80, (int)text_buffer, 0xff);
            _f.text_7 = (int)text_buffer;
            _f.x = draw_text(_f.text_7, 0x78, _f.y, 0);
            LoadStringA(app_instance, 0xc81, (int)text_buffer, 0xff);
            _f.format_8 = (int)text_buffer;
            sprintf((int)_f.text_9, _f.format_8, driver_name(mail[team][page_choice_3].values[0]));
            _f.y += 0x10;
            _f.x = draw_text((int)_f.text_9, 0x78, _f.y, 0);
            _f.y += 0x10;
            LoadStringA(app_instance, 0xc82, (int)text_buffer, 0xff);
            _f.text_6 = (int)text_buffer;
            _f.x = draw_text(_f.text_6, 0x78, _f.y, 0);
        }
        else {
            _f.y += 0x10;
            LoadStringA(app_instance, 0xfac, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            _f.x = draw_text(_f.text_5, 0x78, _f.y, 0);
            LoadStringA(app_instance, 0xfad, (int)text_buffer, 0xff);
            _f.format_7 = (int)text_buffer;
            sprintf((int)_f.text_9, _f.format_7, driver_name(mail[team][page_choice_3].values[0]));
            _f.y += 0x10;
            _f.x = draw_text((int)_f.text_9, 0x78, _f.y, 0);
            switch (mail[team][page_choice_3].values[1]) {
            case 1:
                LoadStringA(app_instance, 0xfae, (int)text_buffer, 0xff);
                _f.format_6 = (int)text_buffer;
                sprintf((int)_f.text_9, _f.format_6);
                break;
            case 2:
                LoadStringA(app_instance, 0xfaf, (int)text_buffer, 0xff);
                _f.format_5 = (int)text_buffer;
                sprintf((int)_f.text_9, _f.format_5);
                break;
            case 3:
                LoadStringA(app_instance, 0xfb0, (int)text_buffer, 0xff);
                _f.format_4 = (int)text_buffer;
                sprintf((int)_f.text_9, _f.format_4);
                break;
            case 4:
                LoadStringA(app_instance, 0xfb1, (int)text_buffer, 0xff);
                _f.format_3 = (int)text_buffer;
                sprintf((int)_f.text_9, _f.format_3);
                break;
            case 5:
                LoadStringA(app_instance, 0xfbe, (int)text_buffer, 0xff);
                _f.format_2 = (int)text_buffer;
                sprintf((int)_f.text_9, _f.format_2);
                break;
            default:
                LoadStringA(app_instance, 0xfbf, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)_f.text_9, _f.format);
                break;
            }
            _f.x = draw_text((int)_f.text_9, _f.x, _f.y, 0);
        }
        break;
    }
    if (mail[team][page_choice_3].values[1] == 0x64) {
        LoadStringA(app_instance, 0xc83, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        strcpy((int)_f.text_9, _f.text_4);
    }
    else {
        LoadStringA(app_instance, 0xfc0, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        strcpy((int)_f.text_9, _f.text_3);
    }
    _f.y += 0x20;
    _f.x = draw_text((int)_f.text_9, 0x78, _f.y, 0);
    LoadStringA(app_instance, 0xfca, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_coloured_panel_text(_f.text_2, 0x122, _f.y + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xfca, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, 0x122, _f.y + 0x32, 0);
}
