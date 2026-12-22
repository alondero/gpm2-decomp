// MATCH: exact
// Oracle function at virtual address 0x00484ef0.

#include "car.h"

extern int unused_0;
extern short race_team;
extern short focus_car;
extern short car_count;
extern unsigned char session_type;
extern char text_colour;
extern char DAT_00718788;
extern char DAT_00718884[];
extern char DAT_00718888[];
extern int draw_number();
extern int draw_text();
extern int draw_line();
extern int fill_rectangle();
extern int restore_area();
extern int team_car();
extern int car_is_running();
extern int car_number();

void draw_pick_car_on_track_page(void)
{
#pragma pack(push, 1)
    struct {
        int car;
        int other_car;
        int car_3;
        int car_4;
        int colour;
        int local_10;
        int local_c;
        int number;
        int colour_2;
    } _f;
#pragma pack(pop)

    _f.car_3 = 0;
    _f.car_4 = team_car(0, race_team);
    _f.other_car = team_car(1, race_team);
    _f.car = team_car(2, race_team);
    if (DAT_00718788 > 0 && session_type != 5) {
        DAT_00718788 = 0;
    }
    restore_area(0, 0, 0x13a, 0xe6);
    for (; car_count > _f.car_3; _f.car_3++) {
        if (car_is_running(_f.car_3) != 0) {
            _f.local_10 = cars[_f.car_3].y;
            _f.local_c = cars[_f.car_3].x;
            restore_area(_f.local_c, _f.local_10, 8, 8);
            text_colour = 0xb;
            if ((_f.car_3 + 0) == _f.car_4) {
                _f.colour_2 = 0xe0;
            }
            else {
                if ((_f.car_3 + 0) == _f.other_car) {
                    _f.colour_2 = 0xdc;
                    text_colour = 0xa;
                }
                else {
                    if ((_f.car_3 + 0) == _f.car) {
                        _f.colour_2 = 0xb;
                        text_colour = 0xa;
                    }
                    else {
                        if ((cars[focus_car].position + 0) < cars[_f.car_3].position) {
                            _f.colour_2 = 0xb4;
                        }
                        else {
                            _f.colour_2 = 0x32;
                        }
                    }
                }
            }
            if (_f.local_c + 0x13 >= 0x280) {
                _f.local_c = 0x26d;
            }
            _f.colour = _f.colour_2 + 1;
            draw_line(_f.local_c + 1, _f.local_10, _f.local_c + 0x11, _f.local_10, _f.colour);
            draw_line(_f.local_c + 1, _f.local_10 + 0xd, _f.local_c + 0x11, _f.local_10 + 0xd, _f.colour);
            draw_line(_f.local_c, _f.local_10 + 1, _f.local_c, _f.local_10 + 0xd, _f.colour);
            draw_line(_f.local_c + 0x11, _f.local_10 + 1, _f.local_c + 0x11, _f.local_10 + 0xd, _f.colour);
            fill_rectangle(_f.local_c + 1, _f.local_10 + 1, _f.local_c + 0x11, _f.local_10 + 0xc, _f.colour_2);
            _f.number = car_number(_f.car_3);
            if (_f.number < 0xa) {
                _f.local_c += 4;
            }
            draw_number(_f.number, _f.local_c + 3, cars[_f.car_3].y, 0);
            goto LAB_0048531f;
            if (cars[_f.car_3].state == 0x84 || cars[_f.car_3].state == 0x85 || cars[_f.car_3].state == 0x86) {
                draw_text((int)DAT_00718884, _f.local_c + 7, cars[_f.car_3].y, 0);
            }
            else {
                if (session_type == 5) {
                    if (cars[_f.car_3].position < 9) {
                        _f.local_c += 4;
                    }
                    draw_number(cars[_f.car_3].position + 1, _f.local_c + 3, cars[_f.car_3].y, 0);
                }
                else {
                    draw_text((int)DAT_00718888, _f.local_c + 3, cars[_f.car_3].y, 0);
                }
            }
        }
    LAB_0048531f:
        ;
    }
}
