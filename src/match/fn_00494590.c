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

void FUN_00494590(int param_1, int redraw)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        int count;
        int car;
        int y;
        int x;
        int y_2;
        int x_2;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.count = 0;
    _f.x_2 = 0x27f;
    _f.local_20 = 0;
    _f.y_2 = 0x1cb;
    _f.local_4 = 0;
    if (race_view_on == 0 || windows[0].page_draw != (int)draw_race_page) {
    }
    else {
        if (network_mode != 0 && network_player != 0) {
            FUN_00494860();
        }
        else {
            for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
                if (param_1 != 0 && car_is_running(_f.car) != 0 && cars[_f.car].hidden == 0) {
                    _f.x = cars[_f.car].x - 4;
                    _f.y = cars[_f.car].y - 4;
                    _f.x = (_f.x < 0x26a ? _f.x : 0x26a) > 0 ? (_f.x < 0x26a ? _f.x : 0x26a) : 0;
                    _f.y = (_f.y < 0x1ba ? _f.y : 0x1ba) > 0 ? (_f.y < 0x1ba ? _f.y : 0x1ba) : 0;
                    restore_area(_f.x, _f.y, 0x16, 0x12);
                }
                else {
                    restore_area(cars[_f.car].x, cars[_f.car].y, 8, 8);
                }
            }
        }
        for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
            if (FUN_004940e0(_f.car) != 0) {
                _f.x_2 = cars[_f.car].x < _f.x_2 ? cars[_f.car].x : _f.x_2;
                _f.local_20 = cars[_f.car].x + 8 > _f.local_20 ? cars[_f.car].x + 8 : _f.local_20;
                _f.y_2 = cars[_f.car].y < _f.y_2 ? cars[_f.car].y : _f.y_2;
                _f.local_4 = cars[_f.car].y + 8 > _f.local_4 ? cars[_f.car].y + 8 : _f.local_4;
                _f.count++;
            }
        }
        if (redraw != 0) {
            show_area(_f.x_2, _f.y_2, _f.local_20 - _f.x_2, _f.local_4 - _f.y_2);
        }
    }
}
