// MATCH: exact
// Oracle function at virtual address 0x00525f40.

#include "control.h"
#include "car.h"
#include "team.h"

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

void draw_tv_coverage_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int local_3c;
        int local_38;
        int text_6;
        int text_7;
        int car;
        int count;
        int team;
        int count_2;
        int other_team;
        int y;
        int x;
        int local_10;
        int name;
        int driver;
        int picture;
    } _f;
#pragma pack(pop)

    draw_page_background(0x65);
    LoadStringA(app_instance, 0x233f, (int)text_buffer, 0xff);
    _f.text_7 = (int)text_buffer;
    draw_aligned_text(_f.text_7, 0xb, 0x16, 0xa, 0, 0);
    LoadStringA(app_instance, 0x233f, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    draw_aligned_text(_f.text_6, 9, 0x14, 0xdc, 0, 0);
    _f.team = 0xd;
    _f.count_2 = 0;
    for (_f.other_team = 0; (_f.other_team + 0) < _f.team; _f.other_team++) {
        if (teams[_f.other_team].control != 2) {
            if (teams[_f.other_team].race_driver[0] >= 0) {
                _f.count_2++;
            }
            if (teams[_f.other_team].race_driver[1] >= 0) {
                _f.count_2++;
            }
        }
    }
    _f.count_2 = _f.team & -2;
    _f.local_10 = _f.team * 2;
    _f.count = 0;
    text_colour = 0xb;
    for (_f.other_team = 0; _f.local_10 > _f.other_team; _f.other_team++) {
        if (teams[_f.other_team >> 1].control != 2) {
            _f.car = teams[_f.other_team >> 1].race_driver[_f.other_team & 1];
            if (_f.car >= 0) {
                _f.driver = cars[_f.car].driver;
                _f.team = cars[_f.car].team;
                _f.name = driver_name(_f.driver);
                if (_f.count >= _f.count_2) {
                    _f.x = 0x14a;
                }
                else {
                    _f.x = 0x14;
                }
                if (_f.count >= _f.count_2) {
                    _f.local_38 = (_f.count - _f.count_2) * 0x14;
                }
                else {
                    _f.local_38 = _f.count * 0x14;
                }
                FUN_00409430(teams[_f.other_team >> 1].logo, _f.x, _f.local_38 + 0x57, 0x20, 0x20, graphics_buffer);
                if (_f.count >= _f.count_2) {
                    _f.local_3c = (_f.count - _f.count_2) * 0x14;
                }
                else {
                    _f.local_3c = _f.count * 0x14;
                }
                draw_text(_f.name, _f.x + 0x14, _f.local_3c + 0x57, 0);
                _f.count++;
            }
        }
    }
    LoadStringA(app_instance, 0x2749, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_text(_f.text_5, 0x14, 0x159, 0);
    for (_f.picture = 0; _f.picture < 3; _f.picture++) {
        _f.x = _f.picture * 0x14 + 0x96;
        draw_picture(_f.picture, _f.x, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        _f.x = _f.picture * 0x14 + 0x1cc;
        draw_picture(_f.picture, _f.x, 0x3e, 0x14, 0x14, graphics_buffer + 0xa000);
        if (_f.picture < 3) {
            _f.y = _f.picture * 0x15 + 0x16b;
            _f.x = 0x14;
            draw_picture(_f.picture, _f.x, _f.y, 0x14, 0x14, graphics_buffer + 0xa000);
        }
        LoadStringA(app_instance, _f.picture + 0x206c, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        draw_text(_f.text_4, _f.x + 0x19, _f.y + 2, 0);
    }
    LoadStringA(app_instance, 0x2521, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_text(_f.text_3, page_controls[3].left + 0x1c, page_controls[3].top - 0x14, 0);
    LoadStringA(app_instance, 0x2685, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_text(_f.text_2, page_controls[3].left + 0x1c, page_controls[3].top + 4, 0);
    LoadStringA(app_instance, 0x2686, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, page_controls[4].left + 0x1c, page_controls[4].top + 4, 0);
    FUN_00526450(0);
}
