// MATCH: exact
// Oracle function at virtual address 0x004db4b0.

#include "staff.h"

extern char DAT_005beb92[];
extern int page_choice_3;
extern char designer_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071a890[];
extern char component_names[];
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_driver();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004db4b0(int team)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int format;
        int format_2;
        int text_4;
        int text_5;
        int text_6;
        int y;
        int local_e4;
        int count;
        int y_2;
        int seat;
        int i;
        int x;
        int y_3;
        char text_7[200];
    } _f;
#pragma pack(pop)

    _f.y_2 = 0x69;
    _f.y = 0;
    _f.local_e4 = 0;
    LoadStringA(app_instance, 0xfd2, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    draw_text(_f.text_6, 0x78, 0x64, 0);
    LoadStringA(app_instance, 0xfd3, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_text(_f.text_5, 0x78, 0x57, 0);
    _f.y_2 += 0x14;
    LoadStringA(app_instance, 0xfd4, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    draw_text(_f.text_4, 0x78, _f.y_2, 0);
    LoadStringA(app_instance, 0xfd5, (int)text_buffer, 0xff);
    _f.format_2 = (int)text_buffer;
    sprintf((int)_f.text_7, _f.format_2);
    _f.y_2 += 0x10;
    draw_text((int)_f.text_7, 0x78, _f.y_2, 0);
    LoadStringA(app_instance, 0xfd6, (int)text_buffer, 0xff);
    _f.format = (int)text_buffer;
    sprintf((int)_f.text_7, _f.format);
    _f.y_2 += 0x10;
    draw_text((int)_f.text_7, 0x78, _f.y_2, 0);
    _f.y_3 = _f.y_2;
    for (_f.seat = 0; _f.seat < 3; _f.seat++) {
        _f.x = _f.seat * 0x82 + 0x78;
        _f.y_2 = _f.y_3;
        _f.count = 0;
        if (_f.seat != 2 || find_driver(team, _f.seat) != 0) {
            sprintf((int)_f.text_7, (int)DAT_0071a890, driver_name(find_driver(team, _f.seat) - 1));
            _f.y_2 += 0x10;
            draw_text((int)_f.text_7, _f.x, _f.y_2, 0);
            _f.y_2 += 3;
            for (_f.i = 0; _f.i < 0x11 && _f.count < 3; _f.i++) {
                if ((*(int *)((int)((unsigned int)(int)DAT_005beb92 + ((team + 0) * 0xb7c) + page_choice_3 * 0x2a) + _f.seat * 4) & 1 << _f.i) != 0) {
                    _f.y_2 += 0x10;
                    draw_text(*(int *)(component_names + _f.i * 4), _f.x, _f.y_2, 0);
                    _f.count++;
                }
            }
            if (_f.count >= 3) {
                _f.local_e4 = 1;
            }
            if (*(int *)((int)((unsigned int)(int)DAT_005beb92 + ((team + 0) * 0xb7c) + page_choice_3 * 0x2a) + _f.seat * 4) == 0) {
                _f.y_2 += 0x10;
                LoadStringA(app_instance, 0xfd8, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                draw_text(_f.text_3, _f.x, _f.y_2, 0);
            }
        }
        if ((_f.y + 0) < _f.y_2) {
            _f.y = _f.y_2;
        }
    }
    _f.y_2 = _f.y;
    if (_f.local_e4 != 0) {
        _f.y_2 += 0x10;
        LoadStringA(app_instance, 0x2295, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, 0x78, _f.y_2, 0);
    }
    _f.y_2 += 0x10;
    LoadStringA(app_instance, 0xfd9, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, 0x78, _f.y_2, 0);
    draw_coloured_panel_text((int)(designer_names + (char)designers[find_designer(team)].id * 0x14), 0x122, _f.y_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((int)(designer_names + (char)designers[find_designer(team)].id * 0x14), 0x122, _f.y_2 + 0x32, 0);
}
