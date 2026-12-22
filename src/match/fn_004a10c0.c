// MATCH: exact
// Oracle function at virtual address 0x004a10c0.

#include "car.h"

extern int DAT_00638ba8;
extern short focus_car;
extern short race_view_on;
extern unsigned char session_type;
extern int draw_line();
extern int find_window();
extern int FUN_004f7450();
extern int push_window();
extern int pop_window();
extern int rand();

void FUN_004a10c0(int car, int param_2)
{
#pragma pack(push, 1)
    struct {
        int best_speed;
        int top;
        int left;
        int sample_count;
        int bottom;
        int window;
        int lap_speed;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.sample_count = (int)&cars[car].sample_count;
    _f.lap_speed = (int)&cars[car].lap_speed[*(short *)(_f.sample_count)];
    _f.best_speed = (int)&cars[car].best_speed[*(short *)(_f.sample_count)];
    if (*(short *)(_f.sample_count) >= 0xdc) {
    }
    else {
        if (session_type == 5) {
            _f.local_4 = 1;
        }
        else {
            _f.local_4 = 0;
        }
        param_2 -= rand() * 0x258 / 0x7fff;
        param_2 = param_2 / 0x64;
        if (param_2 > 0xff) {
            param_2 = 0xff;
        }
        if (param_2 < 0) {
            param_2 = 0;
        }
        cars[car].lap_speed[*(short *)(_f.sample_count)] = (char)param_2;
        cars[car].lap_zone[*(short *)(_f.sample_count)] = *(char *)(car * 0x606 + DAT_00638ba8 + 0x28);
        if (race_view_on == 0) {
            return;
        }
        else {
            if (focus_car == car) {
                _f.window = find_window(3);
                if (_f.window != -1) {
                    push_window(_f.window);
                    _f.left = *(short *)(_f.sample_count) + 0x17;
                    if (*(short *)(_f.sample_count) != 0) {
                        _f.top = 0xb6 - (*(unsigned char *)(_f.lap_speed - 1) >> 1);
                    }
                    else {
                        _f.top = 0xb6;
                    }
                    _f.bottom = 0xb6 - (*(unsigned char *)(_f.lap_speed) >> 1);
                    _f.top = _f.top < 0xaa ? _f.top : 0xaa;
                    _f.bottom = _f.bottom < 0xaa ? _f.bottom : 0xaa;
                    draw_line(_f.left, _f.top, _f.left + 1, _f.bottom, 0x19);
                    draw_line(_f.left + 1, _f.top, _f.left + 2, _f.bottom, 0x19);
                    if (cars[car].laps_since_pit > _f.local_4) {
                        if (*(short *)(_f.sample_count) != 0) {
                            _f.top = (*(unsigned char *)(_f.best_speed - 1) - *(unsigned char *)(_f.lap_speed - 1) >> 3) + 0x94;
                        }
                        else {
                            _f.top = 0x94;
                        }
                        _f.bottom = (*(unsigned char *)(_f.best_speed) - *(unsigned char *)(_f.lap_speed) >> 3) + 0x94;
                        _f.top = _f.top < 0xaa ? _f.top : 0xaa;
                        _f.bottom = _f.bottom < 0xaa ? _f.bottom : 0xaa;
                        draw_line(_f.left, _f.top, _f.left + 1, _f.bottom, 0xe0);
                        draw_line(_f.left, _f.top + 1, _f.left + 1, _f.bottom + 1, 0xe0);
                    }
                    FUN_004f7450();
                    pop_window();
                }
            }
        }
    }
}
