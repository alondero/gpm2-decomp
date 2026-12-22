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

void FUN_004db4b0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_dc = 0x69;
    _f.local_e8 = 0;
    _f.local_e4 = 0;
    LoadStringA(app_instance, 0xfd2, (int)text_buffer, 0xff);
    _f.local_ec = (int)text_buffer;
    draw_text(_f.local_ec, 0x78, 0x64, 0);
    LoadStringA(app_instance, 0xfd3, (int)text_buffer, 0xff);
    _f.local_f0 = (int)text_buffer;
    draw_text(_f.local_f0, 0x78, 0x57, 0);
    _f.local_dc += 0x14;
    LoadStringA(app_instance, 0xfd4, (int)text_buffer, 0xff);
    _f.local_f4 = (int)text_buffer;
    draw_text(_f.local_f4, 0x78, _f.local_dc, 0);
    LoadStringA(app_instance, 0xfd5, (int)text_buffer, 0xff);
    _f.local_f8 = (int)text_buffer;
    sprintf((int)_f.local_c8, _f.local_f8);
    _f.local_dc += 0x10;
    draw_text((int)_f.local_c8, 0x78, _f.local_dc, 0);
    LoadStringA(app_instance, 0xfd6, (int)text_buffer, 0xff);
    _f.local_fc = (int)text_buffer;
    sprintf((int)_f.local_c8, _f.local_fc);
    _f.local_dc += 0x10;
    draw_text((int)_f.local_c8, 0x78, _f.local_dc, 0);
    _f.local_cc = _f.local_dc;
    for (_f.local_d8 = 0; _f.local_d8 < 3; _f.local_d8++) {
        _f.local_d0 = _f.local_d8 * 0x82 + 0x78;
        _f.local_dc = _f.local_cc;
        _f.local_e0 = 0;
        if (_f.local_d8 != 2 || find_driver(param_1, _f.local_d8) != 0) {
            sprintf((int)_f.local_c8, (int)DAT_0071a890, driver_name(find_driver(param_1, _f.local_d8) - 1));
            _f.local_dc += 0x10;
            draw_text((int)_f.local_c8, _f.local_d0, _f.local_dc, 0);
            _f.local_dc += 3;
            for (_f.local_d4 = 0; _f.local_d4 < 0x11 && _f.local_e0 < 3; _f.local_d4++) {
                if ((*(int *)((int)((unsigned int)(int)DAT_005beb92 + ((param_1 + 0) * 0xb7c) + page_choice_3 * 0x2a) + _f.local_d8 * 4) & 1 << _f.local_d4) != 0) {
                    _f.local_dc += 0x10;
                    draw_text(*(int *)(component_names + _f.local_d4 * 4), _f.local_d0, _f.local_dc, 0);
                    _f.local_e0++;
                }
            }
            if (_f.local_e0 >= 3) {
                _f.local_e4 = 1;
            }
            if (*(int *)((int)((unsigned int)(int)DAT_005beb92 + ((param_1 + 0) * 0xb7c) + page_choice_3 * 0x2a) + _f.local_d8 * 4) == 0) {
                _f.local_dc += 0x10;
                LoadStringA(app_instance, 0xfd8, (int)text_buffer, 0xff);
                _f.local_100 = (int)text_buffer;
                draw_text(_f.local_100, _f.local_d0, _f.local_dc, 0);
            }
        }
        if ((_f.local_e8 + 0) < _f.local_dc) {
            _f.local_e8 = _f.local_dc;
        }
    }
    _f.local_dc = _f.local_e8;
    if (_f.local_e4 != 0) {
        _f.local_dc += 0x10;
        LoadStringA(app_instance, 0x2295, (int)text_buffer, 0xff);
        _f.local_104 = (int)text_buffer;
        draw_text(_f.local_104, 0x78, _f.local_dc, 0);
    }
    _f.local_dc += 0x10;
    LoadStringA(app_instance, 0xfd9, (int)text_buffer, 0xff);
    _f.local_108 = (int)text_buffer;
    draw_text(_f.local_108, 0x78, _f.local_dc, 0);
    draw_coloured_panel_text((int)(designer_names + (char)designers[find_designer(param_1)].id * 0x14), 0x122, _f.local_dc + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((int)(designer_names + (char)designers[find_designer(param_1)].id * 0x14), 0x122, _f.local_dc + 0x32, 0);
}
