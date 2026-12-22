// MATCH: exact
// Oracle function at virtual address 0x0051ae30.

#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c240[];
extern char DAT_0071c248[];
extern char DAT_0071c260[];
extern char DAT_0071c264[];
extern int draw_text();
extern int draw_centred_text();
extern int text_width();
extern int driver_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_0051ae30(void)
{
#pragma pack(push, 1)
    struct {
        int local_1bc;
        int local_1b8;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int local_18c;
        int i;
        int car;
        int other_car;
        int local_17c;
        char local_178[4];
        char local_174[152];
        int y;
        char local_d8[4];
        char local_d4[152];
        int x;
        int local_38;
        char text_11[52];
    } _f;
#pragma pack(pop)

    for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
        *(int *)(_f.local_178 + _f.other_car * 4) = _f.other_car;
        if (cars[_f.other_car].status == session_type || cars[_f.other_car].status == session_type + 0x14) {
            _f.local_18c = 1;
        }
        else {
            _f.local_18c = 0;
        }
        if (_f.local_18c == 0) {
            *(int *)(_f.local_d8 + _f.other_car * 4) = 0x7fffffff;
        }
        else {
            if (cars[_f.other_car].lap < 2 || cars[_f.other_car].best_minutes > 5) {
                *(int *)(_f.local_d8 + _f.other_car * 4) = 0xffffff;
            }
            else {
                *(int *)(_f.local_d8 + _f.other_car * 4) = cars[_f.other_car].best_minutes * 0xea60 + cars[_f.other_car].best_seconds * 0x3e8 + cars[_f.other_car].best_fraction;
            }
        }
    }
    for (_f.other_car = 0; _f.other_car < 0x26; _f.other_car++) {
        for (_f.i = 0; _f.i < 0x26; _f.i++) {
            if (*(int *)(_f.local_d4 + _f.i * 4) < *(int *)(_f.local_d8 + _f.i * 4)) {
                _f.local_17c = *(int *)(_f.local_d4 + _f.i * 4);
                *(int *)(_f.local_d4 + _f.i * 4) = *(int *)(_f.local_d8 + _f.i * 4);
                *(int *)(_f.local_d8 + _f.i * 4) = _f.local_17c;
                _f.local_38 = *(int *)(_f.local_174 + _f.i * 4);
                *(int *)(_f.local_174 + _f.i * 4) = *(int *)(_f.local_178 + _f.i * 4);
                *(int *)(_f.local_178 + _f.i * 4) = _f.local_38;
                continue;
            }
        }
    }
    text_colour = 0xa;
    LoadStringA(app_instance, 0x2339, (int)text_buffer, 0xff);
    _f.text_10 = (int)text_buffer;
    draw_centred_text(_f.text_10, 0x140, 0x3f, 9);
    text_colour = 0xe0;
    LoadStringA(app_instance, 0x2339, (int)text_buffer, 0xff);
    _f.text_9 = (int)text_buffer;
    draw_centred_text(_f.text_9, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, (int)text_buffer, 0xff);
    _f.text_8 = (int)text_buffer;
    draw_text(_f.text_8, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, (int)text_buffer, 0xff);
    _f.text_7 = (int)text_buffer;
    draw_text(_f.text_7, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    draw_text(_f.text_6, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_text(_f.text_5, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    draw_text(_f.text_4, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_text(_f.text_3, 0x223, 0x88, 0);
    if (session_type == 5) {
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, 0x125, 0x88, 0);
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0x263, 0x88, 0);
    }
    if (session_type < 5) {
    }
    text_colour = 0xb;
    for (_f.other_car = 0; _f.other_car < 0x1a; _f.other_car++) {
        if (_f.other_car >= 0xd) {
            _f.x = 0x145;
        }
        else {
            _f.x = 7;
        }
        if (_f.other_car >= 0xd) {
            _f.local_1b8 = _f.other_car - 0xd << 4;
        }
        else {
            _f.local_1b8 = _f.other_car << 4;
        }
        _f.y = _f.local_1b8 + 0x98;
        _f.car = *(int *)(_f.local_178 + _f.other_car * 4);
        if ((race_flags & 8) != 0 && (_f.car < 0 || _f.car > 0xb)) {
            continue;
        }
        if (cars[_f.car].status == session_type || cars[_f.car].status == session_type + 0x14) {
            _f.local_1bc = 1;
        }
        else {
            _f.local_1bc = 0;
        }
        if (_f.local_1bc == 0) {
            continue;
        }
        text_colour = 0xb;
        if (teams[cars[_f.car].team].control == 1) {
            text_colour = 0xdc;
        }
        sprintf((int)_f.text_11, (int)DAT_0071c240, _f.other_car + 1);
        draw_text((int)_f.text_11, _f.x, _f.y, 0);
        draw_text(driver_name(cars[_f.car].driver), _f.x + 0x16, _f.y, 0);
        draw_text((int)(team_names + teams[cars[_f.car].team].name * 0x14), _f.x + 0x87, _f.y, 0);
        if (cars[_f.car].best_minutes > 5 || (cars[_f.car].best_minutes > 5 && cars[_f.car].lap < 2)) {
            sprintf((int)_f.text_11, (int)DAT_0071c248);
        }
        else {
            sprintf((int)_f.text_11, "%d:%.2d.%.3d", cars[_f.car].best_minutes, cars[_f.car].best_seconds, cars[_f.car].best_fraction);
        }
        draw_text((int)_f.text_11, _f.x + 0xdf, _f.y, 0);
        if (cars[_f.car].best_minutes > 5 || (cars[_f.car].best_minutes > 5 && cars[_f.car].lap < 2)) {
            strcpy((int)_f.text_11, (int)DAT_0071c260);
        }
        else {
            sprintf((int)_f.text_11, (int)DAT_0071c264, cars[_f.car].best_lap_number);
        }
        if (session_type == 5) {
            draw_text((int)_f.text_11, _f.x + 0x12e - text_width((int)_f.text_11, 0), _f.y, 0);
        }
    }
    if ((race_flags & 8) != 0) {
    }
    else {
        _f.other_car = 0;
    }
}
