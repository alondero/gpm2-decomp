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

void FUN_00530580(int data)
{
#pragma pack(push, 1)
    struct {
        int car;
        int redraw;
        int other_car;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int data;
        int car_3;
    } _f;
#pragma pack(pop)

    _f.data = data;
    _f.redraw = 0;
    if (windows[0].page_draw == (int)draw_race_page && ui_mode == 0xb) {
        _f.redraw = 1;
    }
    if (_f.redraw != 0) {
        if (palette_is_black() != 0) {
        }
        else {
            fade_to_black((int)no_key_action);
            load_backdrop((int)DAT_0071c798, 0x104);
            restore_screen();
        }
        push_window(0);
    }
    for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
        *(char *)(DAT_00645d13 + _f.other_car * 4) = 0;
    }
    _f.local_10 = *(unsigned char *)(data);
    data++;
    _f.local_18 = *(unsigned char *)(data);
    data++;
    if (_f.redraw != 0) {
        if (_f.local_18 == 1) {
            FUN_00494860();
            FUN_00481230(0);
        }
        else {
            if (_f.local_18 == 0) {
                for (_f.car = 0; _f.car < 0x27; _f.car++) {
                    if (cars[_f.car].x >= 0 && cars[_f.car].x <= 0x278 && cars[_f.car].y >= 0 && cars[_f.car].y <= 0x190) {
                        restore_area(cars[_f.car].x, cars[_f.car].y, 8, 8);
                    }
                }
            }
        }
    }
    _f.data = data;
    _f.local_14 = 0;
    _f.car_3 = -1;
    for (_f.car = 0; _f.local_10 > _f.car; _f.car++) {
        _f.other_car = *(unsigned char *)(data);
        data++;
        _f.local_c = _f.other_car & 0xf;
        _f.other_car >>= 4;
        if ((_f.car_3 + 0) >= _f.other_car) {
            _f.local_14 += 0x10;
        }
        _f.car_3 = _f.other_car;
        if ((_f.other_car += _f.local_14) < 0 || _f.other_car >= 0x27) {
        }
        else {
            cars[_f.other_car].x = *(unsigned char *)(data) * 3;
            data++;
            cars[_f.other_car].y = *(unsigned char *)(data) * 2;
            data++;
            cars[_f.other_car].heading = _f.local_c;
            cars[_f.other_car].state = *(unsigned char *)(data);
            data++;
            *(char *)(DAT_00645d13 + _f.other_car * 4) = 1;
            *(char *)(DAT_00645d10 + _f.other_car * 4) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8);
            *(char *)(DAT_00645d11 + _f.other_car * 4) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 2);
            *(char *)(DAT_00645d12 + _f.other_car * 4) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0xa);
            if (_f.redraw != 0 && ui_mode == 0xb) {
                FUN_004940e0(_f.other_car);
            }
        }
    }
    if (_f.redraw != 0) {
        show_area(0, 0, 0x280, 0x190);
        pop_window();
        FUN_004f54e0(find_window(1));
        FUN_004f6bb0(focus_car, 0);
    }
}
