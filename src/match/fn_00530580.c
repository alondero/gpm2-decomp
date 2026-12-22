// MATCH: exact
// Oracle function at virtual address 0x00530580.

#include "window.h"
#include "car.h"

extern char no_key_action[];
extern char draw_race_page[];
extern int DAT_00638ba8;
extern short focus_car;
extern char DAT_00645d10[];
extern char DAT_00645d11[];
extern char DAT_00645d12[];
extern char DAT_00645d13[];
extern char ui_mode;
extern char DAT_0071c798[];
extern int palette_is_black();
extern int load_backdrop();
extern int restore_screen();
extern int show_area();
extern int FUN_00481230();
extern int FUN_004940e0();
extern int FUN_00494860();
extern int restore_area();
extern int fade_to_black();
extern int FUN_004f54e0();
extern int find_window();
extern int FUN_004f6bb0();
extern int push_window();
extern int pop_window();

void FUN_00530580(int param_1)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_8 = param_1;
    _f.local_20 = 0;
    if (windows[0].page_draw == (int)draw_race_page && ui_mode == 0xb) {
        _f.local_20 = 1;
    }
    if (_f.local_20 != 0) {
        if (palette_is_black() != 0) {
        }
        else {
            fade_to_black((int)no_key_action);
            load_backdrop((int)DAT_0071c798, 0x104);
            restore_screen();
        }
        push_window(0);
    }
    for (_f.local_1c = 0; _f.local_1c < 0x27; _f.local_1c++) {
        *(char *)(DAT_00645d13 + _f.local_1c * 4) = 0;
    }
    _f.local_10 = *(unsigned char *)(param_1);
    param_1++;
    _f.local_18 = *(unsigned char *)(param_1);
    param_1++;
    if (_f.local_20 != 0) {
        if (_f.local_18 == 1) {
            FUN_00494860();
            FUN_00481230(0);
        }
        else {
            if (_f.local_18 == 0) {
                for (_f.local_24 = 0; _f.local_24 < 0x27; _f.local_24++) {
                    if (cars[_f.local_24].x >= 0 && cars[_f.local_24].x <= 0x278 && cars[_f.local_24].y >= 0 && cars[_f.local_24].y <= 0x190) {
                        restore_area(cars[_f.local_24].x, cars[_f.local_24].y, 8, 8);
                    }
                }
            }
        }
    }
    _f.local_8 = param_1;
    _f.local_14 = 0;
    _f.local_4 = -1;
    for (_f.local_24 = 0; _f.local_10 > _f.local_24; _f.local_24++) {
        _f.local_1c = *(unsigned char *)(param_1);
        param_1++;
        _f.local_c = _f.local_1c & 0xf;
        _f.local_1c >>= 4;
        if ((_f.local_4 + 0) >= _f.local_1c) {
            _f.local_14 += 0x10;
        }
        _f.local_4 = _f.local_1c;
        if ((_f.local_1c += _f.local_14) < 0 || _f.local_1c >= 0x27) {
        }
        else {
            cars[_f.local_1c].x = *(unsigned char *)(param_1) * 3;
            param_1++;
            cars[_f.local_1c].y = *(unsigned char *)(param_1) * 2;
            param_1++;
            cars[_f.local_1c].heading = _f.local_c;
            cars[_f.local_1c].state = *(unsigned char *)(param_1);
            param_1++;
            *(char *)(DAT_00645d13 + _f.local_1c * 4) = 1;
            *(char *)(DAT_00645d10 + _f.local_1c * 4) = *(char *)(_f.local_1c * 0x606 + DAT_00638ba8);
            *(char *)(DAT_00645d11 + _f.local_1c * 4) = *(char *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2);
            *(char *)(DAT_00645d12 + _f.local_1c * 4) = *(char *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0xa);
            if (_f.local_20 != 0 && ui_mode == 0xb) {
                FUN_004940e0(_f.local_1c);
            }
        }
    }
    if (_f.local_20 != 0) {
        show_area(0, 0, 0x280, 0x190);
        pop_window();
        FUN_004f54e0(find_window(1));
        FUN_004f6bb0(focus_car, 0);
    }
}
