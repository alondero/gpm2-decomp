// MATCH: exact
// Oracle function at virtual address 0x0049fc90.

#include "result.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_007189d4[];
extern char DAT_007189d8[];
extern char DAT_007189ec[];
extern char DAT_007189fc[];
extern char DAT_00718a00[];
extern char DAT_00718a10[];
extern char DAT_00718a38[];
struct block_12 { char bytes[12]; };
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int fill_area();
extern int FUN_0049fa30();
extern int FUN_004f7540();
extern int FUN_00522490();
extern int FUN_005226a0();
extern int FUN_00522750();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_0049fc90(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        char local_2a4[12];
        int text_3;
        int text_4;
        int text_5;
        int local_28c;
        int car;
        int local_284;
        int i;
        int j;
        int local_278;
        int position;
        int local_270;
        char local_26c[4];
        char local_268[152];
        int other_car;
        char local_1cc[4];
        char local_1c8[152];
        int y;
        int local_12c;
        int local_128;
        int car_3;
        int local_120;
        int local_11c;
        int driver;
        short local_114;
        char pad_1[10];
        char text_6;
        char pad_2[99];
        char local_a4[4];
        char local_a0[152];
        int car_4;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_11c = (int)&_f.local_114;
    if ((race_flags & 8) != 0 || session_type != 5) {
        FUN_004f7540();
        return;
    }
    else {
        if ((race_flags & 0x200) != 0 || session_type != 5) {
        }
        else {
            FUN_0049fa30();
            return;
        }
    }
    _f.y = 0x20;
    text_colour = 0xa;
    for (_f.position = 0; _f.position < 0x27; _f.position++) {
        _f.car_4 = -1;
        _f.car = 0;
        do {
            if (cars[_f.car].position == _f.position && (_f.local_28c = cars[_f.car].status == 5 || cars[_f.car].status == 0x19 ? 1 : 0) != 0) {
                _f.car_4 = _f.car;
                goto LAB_0049fe1a;
            }
            else {
                _f.car++;
            }
        } while (_f.car < 0x27);
    LAB_0049fe1a:
        ;
        if (_f.car_4 != -1) {
            *(int *)(_f.local_26c + _f.position * 4) = _f.car_4;
            *(int *)(_f.local_1cc + _f.position * 4) = (int)((unsigned int)race_times[_f.car_4].minutes * 0x1770 + race_times[_f.car_4].seconds * 0x64) + race_times[_f.car_4].hours * 0x57e40 + race_times[_f.car_4].fraction / 0x64;
            *(int *)(_f.local_a4 + _f.position * 4) = race_times[_f.car_4].laps;
        }
        else {
            *(int *)(_f.local_26c + _f.position * 4) = _f.car_4;
            *(int *)(_f.local_1cc + _f.position * 4) = -3;
            *(int *)(_f.local_a4 + _f.position * 4) = -3;
        }
    }
    for (_f.position = 0; _f.position < 0x26; _f.position++) {
        for (_f.i = 0; _f.i < 0x26; _f.i++) {
            if ((*(int *)(_f.local_a0 + _f.i * 4) + 0) > *(int *)(_f.local_a4 + _f.i * 4)) {
                _f.local_278 = *(int *)(_f.local_1c8 + _f.i * 4);
                *(int *)(_f.local_1c8 + _f.i * 4) = *(int *)(_f.local_1cc + _f.i * 4);
                *(int *)(_f.local_1cc + _f.i * 4) = _f.local_278;
                _f.local_12c = *(int *)(_f.local_a0 + _f.i * 4);
                *(int *)(_f.local_a0 + _f.i * 4) = *(int *)(_f.local_a4 + _f.i * 4);
                *(int *)(_f.local_a4 + _f.i * 4) = _f.local_12c;
                _f.local_12c = *(int *)(_f.local_268 + _f.i * 4);
                *(int *)(_f.local_268 + _f.i * 4) = *(int *)(_f.local_26c + _f.i * 4);
                *(int *)(_f.local_26c + _f.i * 4) = _f.local_12c;
                continue;
            }
            if (*(int *)(_f.local_a0 + ((&_f.i)[0] + 0) * 4) == *(int *)(_f.local_a4 + _f.i * 4) && *(int *)(_f.local_1c8 + ((&_f.i)[0] + 0) * 4) < *(int *)(_f.local_1cc + _f.i * 4)) {
                _f.local_278 = *(int *)(_f.local_1c8 + _f.i * 4);
                *(int *)(_f.local_1c8 + _f.i * 4) = *(int *)(_f.local_1cc + _f.i * 4);
                *(int *)(_f.local_1cc + _f.i * 4) = _f.local_278;
                _f.local_12c = *(int *)(_f.local_a0 + _f.i * 4);
                *(int *)(_f.local_a0 + _f.i * 4) = *(int *)(_f.local_a4 + _f.i * 4);
                *(int *)(_f.local_a4 + _f.i * 4) = _f.local_12c;
                _f.local_12c = *(int *)(_f.local_268 + _f.i * 4);
                *(int *)(_f.local_268 + _f.i * 4) = *(int *)(_f.local_26c + _f.i * 4);
                *(int *)(_f.local_26c + _f.i * 4) = _f.local_12c;
                continue;
            }
        }
    }
    for (_f.j = 0; _f.j < 6; _f.j++) {
        _f.y += 0xf;
        _f.car_3 = *(int *)(_f.local_26c + _f.j * 4);
        _f.driver = cars[_f.car_3].driver;
        if (_f.j == 0) {
            _f.other_car = _f.car_3;
            _f.local_128 = FUN_00522490(_f.other_car);
            _f.local_284 = FUN_005226a0(_f.other_car, _f.local_128);
        }
        draw_text(driver_name(_f.driver), 0x2e, _f.y, 0);
        sprintf((int)&_f.text_6, (int)DAT_007189d4, cars[_f.car_3].lap);
        draw_text((int)&_f.text_6, 0x120 - text_width((int)&_f.text_6, 0), _f.y, 0);
        draw_text((int)(team_names + teams[cars[_f.car_3].team].name * 0x14), 0x9f, _f.y, 0);
        if (cars[_f.car_3].state == 0x82) {
            LoadStringA(app_instance, 0x1c00, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            draw_text(_f.text_5, 0x21, _f.y, 0);
            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            draw_text(_f.text_4, 0xd7, _f.y, 0);
        }
        else {
            draw_number(_f.j + 1, 0x21, _f.y, 0);
            if ((cars[_f.car_3].laps_since_pit <= 1 && cars[_f.car_3].lap > 1) || cars[_f.car_3].state == 0x8d) {
                LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                strcpy((int)&_f.text_6, _f.text_3);
            }
            else {
                if (session_type != 5 || cars[_f.car_3].state == 0x87) {
                    if (session_type == 5) {
                        sprintf((int)&_f.text_6, (int)DAT_007189d8, cars[_f.car_3].race_hours, cars[_f.car_3].race_minutes, cars[_f.car_3].race_seconds, cars[_f.car_3].race_fraction);
                    }
                    else {
                        sprintf((int)&_f.text_6, (int)DAT_007189ec, cars[_f.car_3].lap_minutes, cars[_f.car_3].lap_seconds, cars[_f.car_3].lap_fraction);
                    }
                }
                else {
                    if (_f.j == 0) {
                        _f.text_6 = 0;
                    }
                    else {
                        *(struct block_12 *)&_f.local_114 = *(struct block_12 *)(FUN_00522750((int)_f.local_2a4, _f.other_car, _f.car_3));
                        if (_f.local_114 != 0) {
                            LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
                            _f.text_2 = (int)text_buffer;
                            strcpy((int)&_f.text_6, _f.text_2);
                        }
                        else {
                            _f.local_270 = *(short *)(_f.local_11c + 4);
                            _f.local_4 = *(short *)(_f.local_11c + 6);
                            _f.local_120 = *(short *)(_f.local_11c + 8);
                            draw_text((int)DAT_007189fc, 0xd2, _f.y, 0);
                            sprintf((int)&_f.text_6, (int)DAT_00718a00, _f.local_270, _f.local_4, _f.local_120);
                        }
                    }
                }
            }
            draw_text((int)&_f.text_6, 0xd8, _f.y, 0);
        }
    }
    if ((cars[_f.other_car].laps_since_pit <= 1 && cars[_f.other_car].lap > 1) || cars[_f.other_car].state == 0x8d) {
        LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        strcpy((int)&_f.text_6, _f.text);
    }
    else {
        if ((race_flags & 8) != 0) {
            sprintf((int)&_f.text_6, (int)DAT_00718a10, cars[_f.other_car].lap_hours, cars[_f.other_car].lap_minutes, cars[_f.other_car].lap_seconds, cars[_f.other_car].lap_fraction);
        }
        else {
            if (session_type == 5) {
                sprintf((int)&_f.text_6, "%d.%.2d:%.2d.%.3d", *(short *)(_f.local_284 + 2), *(short *)(_f.local_284 + 4), *(short *)(_f.local_284 + 6), *(short *)(_f.local_284 + 8));
            }
            else {
                sprintf((int)&_f.text_6, (int)DAT_00718a38, *(short *)(_f.local_284 + 4), *(short *)(_f.local_284 + 6), *(short *)(_f.local_284 + 8));
            }
        }
    }
    fill_area(0xd5, 0x2f, 0x3c, 0xf, 0xb);
    draw_text((int)&_f.text_6, 0x107 - text_width((int)&_f.text_6, 0), 0x2f, 0);
}
