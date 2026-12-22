// MATCH: exact
// Oracle function at virtual address 0x004a0c50.

#include "car.h"

extern short race_team;
extern short race_view_on;
extern unsigned char session_type;
extern short race_seat;
extern int draw_line();

void FUN_004a0c50(int car)
{
#pragma pack(push, 1)
    struct {
        int best_speed;
        int i;
        int top;
        int top_2;
        int bottom;
        int left;
        int right;
        int local_10;
        int lap_speed;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.lap_speed = (int)cars[car].lap_speed;
    _f.best_speed = (int)cars[car].best_speed;
    if (race_view_on == 0 || cars[car].seat != race_seat || cars[car].team != race_team) {
    }
    else {
        if (session_type == 5) {
            _f.local_8 = 1;
        }
        else {
            _f.local_8 = 0;
        }
        if (cars[car].laps_since_pit > _f.local_8) {
            _f.left = 0x17;
            _f.right = _f.left;
            _f.top_2 = 0x94;
            _f.top = 0xb6;
            for (_f.i = 0; _f.i < 0xdc; _f.i++) {
                _f.bottom = 0xb6 - (*(unsigned char *)(_f.best_speed) >> 1);
                _f.best_speed++;
                _f.bottom = _f.bottom < 0xaa ? _f.bottom : 0xaa;
                _f.top = _f.top < 0xaa ? _f.top : 0xaa;
                draw_line(_f.left, _f.top, _f.right, _f.bottom, 0x40);
                draw_line(_f.left, _f.top + 1, _f.right, _f.bottom + 1, 0x40);
                _f.left = _f.right;
                _f.right++;
                _f.top = _f.bottom;
            }
        }
        _f.best_speed = (int)cars[car].best_speed;
        _f.left = 0x17;
        _f.right = _f.left;
        _f.top_2 = 0xb6;
        _f.top = _f.top_2;
        _f.top_2 = 0xb6 - (cars[car].lap_speed[0] >> 1);
        _f.top = (*(unsigned char *)(_f.best_speed) - *(unsigned char *)(_f.lap_speed) >> 3) + 0x94;
        for (_f.i = 0; cars[car].sample_count > _f.i; _f.i++) {
            _f.bottom = 0xb6 - (*(unsigned char *)(_f.lap_speed) >> 1);
            _f.bottom = _f.bottom < 0xaa ? _f.bottom : 0xaa;
            _f.top_2 = _f.top_2 < 0xaa ? _f.top_2 : 0xaa;
            draw_line(_f.left, _f.top_2, _f.right, _f.bottom, 0x19);
            draw_line(_f.left + 1, _f.top_2, _f.right + 1, _f.bottom, 0x19);
            _f.top_2 = _f.bottom;
            _f.lap_speed++;
            _f.left = _f.right;
            _f.right++;
        }
        _f.lap_speed = (int)cars[car].lap_speed;
        _f.best_speed = (int)cars[car].best_speed;
        if (cars[car].laps_since_pit > _f.local_8) {
            _f.left = 0x17;
            _f.right = _f.left;
            for (_f.i = 0; cars[car].sample_count > _f.i; _f.i++) {
                _f.local_10 = *(unsigned char *)(_f.best_speed);
                _f.local_4 = *(unsigned char *)(_f.lap_speed);
                _f.bottom = (_f.local_10 - _f.local_4) / 8 + 0x94;
                _f.bottom = _f.bottom < 0xaa ? _f.bottom : 0xaa;
                _f.top = _f.top < 0xaa ? _f.top : 0xaa;
                draw_line(_f.left, _f.top, _f.right, _f.bottom, 0xe0);
                draw_line(_f.left, _f.top + 1, _f.right, _f.bottom + 1, 0xe0);
                _f.top = _f.bottom;
                _f.best_speed++;
                _f.lap_speed++;
                _f.left = _f.right;
                _f.right++;
            }
        }
    }
}
