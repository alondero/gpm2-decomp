// MATCH: exact
// Oracle function at virtual address 0x00525f40.

#include "control.h"
#include "car.h"
#include "team.h"

extern int DAT_00693038;
extern int DAT_00693078;
extern char text_buffer[];
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_picture();
extern int FUN_00409430();
extern int draw_page_background();
extern int draw_aligned_text();
extern int FUN_00526450();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00525f40(void)
{
#pragma pack(push, 1)
    struct {
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    draw_page_background(0x65);
    LoadStringA(app_instance, 0x233f, (int)text_buffer, 0xff);
    _f.local_30 = (int)text_buffer;
    draw_aligned_text(_f.local_30, 0xb, 0x16, 0xa, 0, 0);
    LoadStringA(app_instance, 0x233f, (int)text_buffer, 0xff);
    _f.local_34 = (int)text_buffer;
    draw_aligned_text(_f.local_34, 9, 0x14, 0xdc, 0, 0);
    _f.local_24 = 0xd;
    _f.local_20 = 0;
    for (_f.local_1c = 0; (_f.local_1c + 0) < _f.local_24; _f.local_1c++) {
        if (teams[_f.local_1c].control != 2) {
            if (teams[_f.local_1c].race_driver[0] >= 0) {
                _f.local_20++;
            }
            if (teams[_f.local_1c].race_driver[1] >= 0) {
                _f.local_20++;
            }
        }
    }
    _f.local_20 = _f.local_24 & -2;
    _f.local_10 = _f.local_24 * 2;
    _f.local_28 = 0;
    text_colour = 0xb;
    for (_f.local_1c = 0; _f.local_10 > _f.local_1c; _f.local_1c++) {
        if (teams[_f.local_1c >> 1].control != 2) {
            _f.local_2c = teams[_f.local_1c >> 1].race_driver[_f.local_1c & 1];
            if (_f.local_2c >= 0) {
                _f.local_8 = cars[_f.local_2c].driver;
                _f.local_24 = cars[_f.local_2c].team;
                _f.local_c = driver_name(_f.local_8);
                if (_f.local_28 >= _f.local_20) {
                    _f.local_14 = 0x14a;
                }
                else {
                    _f.local_14 = 0x14;
                }
                if (_f.local_28 >= _f.local_20) {
                    _f.local_38 = (_f.local_28 - _f.local_20) * 0x14;
                }
                else {
                    _f.local_38 = _f.local_28 * 0x14;
                }
                FUN_00409430(teams[_f.local_1c >> 1].logo, _f.local_14, _f.local_38 + 0x57, 0x20, 0x20, graphics_buffer);
                if (_f.local_28 >= _f.local_20) {
                    _f.local_3c = (_f.local_28 - _f.local_20) * 0x14;
                }
                else {
                    _f.local_3c = _f.local_28 * 0x14;
                }
                draw_text(_f.local_c, _f.local_14 + 0x14, _f.local_3c + 0x57, 0);
                _f.local_28++;
            }
        }
    }
    LoadStringA(app_instance, 0x2749, (int)text_buffer, 0xff);
    _f.local_40 = (int)text_buffer;
    draw_text(_f.local_40, 0x14, 0x159, 0);
    for (_f.local_4 = 0; _f.local_4 < 3; _f.local_4++) {
        _f.local_14 = _f.local_4 * 0x14 + 0x96;
        draw_picture(_f.local_4, _f.local_14, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        _f.local_14 = _f.local_4 * 0x14 + 0x1cc;
        draw_picture(_f.local_4, _f.local_14, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        if (_f.local_4 < 3) {
            _f.local_18 = _f.local_4 * 0x15 + 0x16b;
            _f.local_14 = 0x14;
            draw_picture(_f.local_4, _f.local_14, _f.local_18, 0x14, 0x14, graphics_buffer + 0xa000);
        }
        LoadStringA(app_instance, _f.local_4 + 0x206c, (int)text_buffer, 0xff);
        _f.local_44 = (int)text_buffer;
        draw_text(_f.local_44, _f.local_14 + 0x19, _f.local_18 + 2, 0);
    }
    LoadStringA(app_instance, 0x2521, (int)text_buffer, 0xff);
    _f.local_48 = (int)text_buffer;
    draw_text(_f.local_48, page_controls[3].left + 0x1c, DAT_00693038 - 0x14, 0);
    LoadStringA(app_instance, 0x2685, (int)text_buffer, 0xff);
    _f.local_4c = (int)text_buffer;
    draw_text(_f.local_4c, page_controls[3].left + 0x1c, DAT_00693038 + 4, 0);
    LoadStringA(app_instance, 0x2686, (int)text_buffer, 0xff);
    _f.local_50 = (int)text_buffer;
    draw_text(_f.local_50, page_controls[4].left + 0x1c, DAT_00693078 + 4, 0);
    FUN_00526450(0);
}
