// MATCH: exact
// Oracle function at virtual address 0x00525ae0.

#include "team.h"

extern char no_key_action[];
extern char draw_tv_coverage_page[];
extern char tv_coverage_page_action[];
extern unsigned short DAT_00645fe0;
extern unsigned short DAT_00645fe4;
extern short DAT_0066d264;
extern char DAT_0066e4e0[];
extern char text_buffer[];
extern int control_pictures;
extern int page_button_pictures;
extern int graphics_buffer;
extern int app_instance;
extern int control_count;
extern char DAT_0071c4b0[];
extern char DAT_0071c4cc[];
extern char DAT_0071c4d8[];
extern char DAT_0071c4dc[];
extern char DAT_0071c4e0[];
extern char DAT_0071c4e4[];
extern char DAT_0071c4e8[];
extern char DAT_0071c4ec[];
extern int load_file();
extern int palette_is_black();
extern int load_backdrop();
extern int open_page();
extern int add_control();
extern int show_page();
extern int disable_control();
extern int hide_and_fade();
extern int FUN_004f8bf0();
extern int FUN_0050ac70();
extern int FUN_00526e60();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_tv_coverage_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int label;
        int race_driver;
        int count;
        int local_1c;
        int count_2;
        int team;
        int local_10;
        int x;
        int picture;
        int i;
    } _f;
#pragma pack(pop)

    FUN_0050ac70();
    FUN_00526e60();
    control_pictures = page_button_pictures;
    load_file((int)DAT_0071c4b0, graphics_buffer, 0xa000);
    load_file("tv_key.edy", graphics_buffer + 0xa000, 0x4b0);
    if (palette_is_black() != 0) {
        hide_and_fade((int)no_key_action, 0);
        load_backdrop((int)DAT_0071c4cc, 0x104);
    }
    FUN_004f8bf0();
    open_page((int)draw_tv_coverage_page, (int)tv_coverage_page_action, (int)no_key_action);
    add_control(2, (int)DAT_0071c4d8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(-1, (int)DAT_0071c4dc, 0xaa, 0x188, 1, 0, 0, (DAT_0066d264 == 0 ? 0 : 2) + 0xb, 0x8000);
    disable_control(control_count - 1);
    add_control(-2, (int)DAT_0071c4e0, 0xaa, 0x1a6, 1, 0, 0, (DAT_00645fe0 == 0 ? 0 : 2) + 0xb, 0x8000);
    add_control(-3, (int)DAT_0071c4e4, 0x10e, 0x1a6, 1, 0, 0, DAT_00645fe0 == 0 ? 0xd : 0xb, 0x8000);
    LoadStringA(app_instance, 0x2684, (int)text_buffer, 0xff);
    _f.label = (int)text_buffer;
    add_control(-4, _f.label, 0x168, 0x1a4, 2, 1, 1, 0, 0);
    add_control(-5, (int)DAT_0071c4e8, 0xaa, 0x16a, 1, 0, 0, (DAT_00645fe4 == 0 ? 0 : 2) + 0xb, 0x8000);
    disable_control(control_count - 1);
    _f.local_1c = 0xd;
    _f.count = 0;
    _f.count_2 = 0;
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            if (teams[_f.team].race_driver[0] >= 0) {
                _f.count_2++;
            }
            if (teams[_f.team].race_driver[1] >= 0) {
                _f.count_2++;
            }
        }
    }
    _f.count_2 = _f.local_1c & -2;
    for (_f.team = 0; _f.local_1c * 2 > _f.team; _f.team++) {
        if (teams[_f.team >> 1].control != 2) {
            _f.race_driver = teams[_f.team >> 1].race_driver[_f.team & 1];
            if (_f.race_driver >= 0) {
                _f.local_10 = 0;
                for (_f.i = 0; _f.i < 4; _f.i++) {
                    _f.x = ((_f.count + 0) < _f.count_2 ? 0x14 : 0x14a) + _f.i * 0x14 + 0x82;
                    if (_f.i == 3) {
                        _f.x += 0xa;
                        _f.picture = 0x63 - (_f.local_10 == 0 ? 2 : 0);
                    }
                    else {
                        _f.picture = 0xb;
                        if ((1 << _f.i & *(unsigned char *)(DAT_0066e4e0 + _f.race_driver)) != 0) {
                            _f.picture += 2;
                            _f.local_10 = 1;
                        }
                    }
                    if ((_f.count + 0) >= _f.count_2) {
                        _f.local_2c = (_f.count - _f.count_2) * 0x14;
                    }
                    else {
                        _f.local_2c = _f.count * 0x14;
                    }
                    add_control((_f.race_driver << 8) + _f.i, (int)DAT_0071c4ec, _f.x, _f.local_2c + 0x57, 1, 0, 0, _f.picture, 0x8000);
                }
                _f.count++;
            }
        }
    }
    show_page(0);
}
