// MATCH: exact
// Oracle function at virtual address 0x004877e0.

#include "result.h"
#include "car.h"
#include "team.h"

extern short qualifying_count;
extern int FUN_004c3230();

void FUN_004877e0(void)
{
#pragma pack(push, 1)
    struct {
        int car;
        int other_car;
        int car_3;
        int local_1ec;
        int local_1e8;
        int car_4;
        int local_1e0;
        int local_1dc;
        int local_1d8;
        char local_1d4[4];
        char local_1d0[4];
        char local_1cc[460];
    } _f;
#pragma pack(pop)

    _f.car_4 = 0;
    _f.local_1d8 = 0;
    _f.local_1ec = 0x27;
    _f.car = 0;
    for (; _f.car_4 < 0x27; _f.car_4++) {
        cars[_f.car_4].grid_slot = 0x27;
    }
    for (_f.car_4 = 0; (qualifying_count + 0) > _f.car_4; _f.car_4++) {
        _f.car_3 = qualifying_times[_f.car_4].car;
        cars[_f.car_3].qualifying_minutes = qualifying_times[_f.car_4].minutes;
        cars[_f.car_3].qualifying_seconds = qualifying_times[_f.car_4].seconds;
        cars[_f.car_3].qualifying_fraction = qualifying_times[_f.car_4].fraction;
        cars[_f.car_3].grid_slot = _f.car_4;
    }
    return;
    for (; _f.car_4 < 0x27; _f.car_4++) {
        _f.car_3 = _f.car_4;
        if (FUN_004c3230(0, cars[_f.car_3].best_minutes, cars[_f.car_3].best_seconds, cars[_f.car_3].best_fraction, 0, cars[_f.car_4].qualifying_minutes, cars[_f.car_4].qualifying_seconds, cars[_f.car_4].qualifying_fraction) != 0) {
            cars[_f.car_4].qualifying_minutes = cars[_f.car_3].best_minutes;
            cars[_f.car_4].qualifying_seconds = cars[_f.car_3].best_seconds;
            cars[_f.car_4].qualifying_fraction = cars[_f.car_3].best_fraction;
            if (cars[_f.car_4].lap == 1 && teams[cars[_f.car_4].team].last_position >= 5) {
                cars[_f.car_4].qualifying_seconds = cars[_f.car_4].qualifying_seconds + 5;
                if (cars[_f.car_4].qualifying_seconds >= 0x3c) {
                    cars[_f.car_4].qualifying_seconds = 0;
                    (cars[_f.car_4].qualifying_minutes)++;
                }
            }
        }
        cars[_f.car_4].qualifying_minutes = 0x270f;
        cars[_f.car_4].qualifying_seconds = 0x270f;
        cars[_f.car_4].qualifying_fraction = 0x270f;
        cars[_f.car_4].grid_slot = _f.local_1ec - 1;
    }
    for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
        *(int *)(_f.local_1d4 + _f.other_car * 0xc) = cars[_f.other_car].qualifying_minutes;
        *(int *)(_f.local_1d0 + _f.other_car * 0xc) = cars[_f.other_car].qualifying_seconds;
        *(int *)(_f.local_1cc + _f.other_car * 0xc) = cars[_f.other_car].qualifying_fraction;
    }
    for (_f.car_4 = 0; _f.car_4 < 0x27; _f.car_4++) {
        _f.local_1e8 = 0x2710;
        _f.local_1e0 = _f.local_1e8;
        _f.local_1dc = _f.local_1e0;
        for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
            if (FUN_004c3230(0, *(int *)(_f.local_1d4 + _f.other_car * 0xc), *(int *)(_f.local_1d0 + _f.other_car * 0xc), *(int *)(_f.local_1cc + _f.other_car * 0xc), 0, _f.local_1dc, _f.local_1e0, _f.local_1e8) != 0) {
                _f.car = _f.other_car;
                _f.local_1dc = *(int *)(_f.local_1d4 + _f.other_car * 0xc);
                _f.local_1e0 = *(int *)(_f.local_1d0 + _f.other_car * 0xc);
                _f.local_1e8 = *(int *)(_f.local_1cc + _f.other_car * 0xc);
            }
        }
        cars[_f.car].grid_slot = _f.car_4;
        *(int *)(_f.local_1d4 + _f.car * 0xc) = 0x2710;
        *(int *)(_f.local_1d0 + _f.car * 0xc) = 0x2710;
        *(int *)(_f.local_1cc + _f.car * 0xc) = 0x2710;
    }
}
