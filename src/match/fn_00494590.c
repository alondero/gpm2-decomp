// MATCH: exact
// Oracle function at virtual address 0x00494590.

#include "window.h"
#include "car.h"

extern char draw_race_page[];
extern int network_player;
extern int network_mode;
extern short car_count;
extern short race_view_on;
extern int show_area();
extern int FUN_004940e0();
extern int FUN_00494860();
extern int restore_area();
extern int car_is_running();

void FUN_00494590(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_1c = 0;
    _f.local_8 = 0x27f;
    _f.local_20 = 0;
    _f.local_c = 0x1cb;
    _f.local_4 = 0;
    if (race_view_on == 0 || windows[0].page_draw != (int)draw_race_page) {
    }
    else {
        if (network_mode != 0 && network_player != 0) {
            FUN_00494860();
        }
        else {
            for (_f.local_18 = 0; (car_count + 0) > _f.local_18; _f.local_18++) {
                if (param_1 != 0 && car_is_running(_f.local_18) != 0 && cars[_f.local_18].hidden == 0) {
                    _f.local_10 = cars[_f.local_18].x - 4;
                    _f.local_14 = cars[_f.local_18].y - 4;
                    _f.local_10 = (_f.local_10 < 0x26a ? _f.local_10 : 0x26a) > 0 ? (_f.local_10 < 0x26a ? _f.local_10 : 0x26a) : 0;
                    _f.local_14 = (_f.local_14 < 0x1ba ? _f.local_14 : 0x1ba) > 0 ? (_f.local_14 < 0x1ba ? _f.local_14 : 0x1ba) : 0;
                    restore_area(_f.local_10, _f.local_14, 0x16, 0x12);
                }
                else {
                    restore_area(cars[_f.local_18].x, cars[_f.local_18].y, 8, 8);
                }
            }
        }
        for (_f.local_18 = 0; (car_count + 0) > _f.local_18; _f.local_18++) {
            if (FUN_004940e0(_f.local_18) != 0) {
                _f.local_8 = cars[_f.local_18].x < _f.local_8 ? cars[_f.local_18].x : _f.local_8;
                _f.local_20 = cars[_f.local_18].x + 8 > _f.local_20 ? cars[_f.local_18].x + 8 : _f.local_20;
                _f.local_c = cars[_f.local_18].y < _f.local_c ? cars[_f.local_18].y : _f.local_c;
                _f.local_4 = cars[_f.local_18].y + 8 > _f.local_4 ? cars[_f.local_18].y + 8 : _f.local_4;
                _f.local_1c++;
            }
        }
        if (param_2 != 0) {
            show_area(_f.local_8, _f.local_c, _f.local_20 - _f.local_8, _f.local_4 - _f.local_c);
        }
    }
}
