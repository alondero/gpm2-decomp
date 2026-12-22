// MATCH: exact
// Oracle function at virtual address 0x004877e0.

#include "car.h"
#include "team.h"

extern char DAT_006b1ca0[];
extern char DAT_006b1ca8[];
extern char DAT_006b1caa[];
extern char DAT_006b1cac[];
extern short DAT_006b1fac;
extern int FUN_004c3230();

void FUN_004877e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        int local_1e0;
        int local_1dc;
        int local_1d8;
        char local_1d4[4];
        char local_1d0[4];
        char local_1cc[460];
    } _f;
#pragma pack(pop)

    _f.local_1e4 = 0;
    _f.local_1d8 = 0;
    _f.local_1ec = 0x27;
    _f.local_1f8 = 0;
    for (; _f.local_1e4 < 0x27; _f.local_1e4++) {
        cars[_f.local_1e4].grid_slot = 0x27;
    }
    for (_f.local_1e4 = 0; (DAT_006b1fac + 0) > _f.local_1e4; _f.local_1e4++) {
        _f.local_1f0 = *(short *)(DAT_006b1ca0 + _f.local_1e4 * 0x1a);
        cars[_f.local_1f0].qualifying_minutes = *(short *)(DAT_006b1ca8 + _f.local_1e4 * 0x1a);
        cars[_f.local_1f0].qualifying_seconds = *(short *)(DAT_006b1caa + _f.local_1e4 * 0x1a);
        cars[_f.local_1f0].qualifying_fraction = *(short *)(DAT_006b1cac + _f.local_1e4 * 0x1a);
        cars[_f.local_1f0].grid_slot = _f.local_1e4;
    }
    return;
    for (; _f.local_1e4 < 0x27; _f.local_1e4++) {
        _f.local_1f0 = _f.local_1e4;
        if (FUN_004c3230(0, cars[_f.local_1f0].best_minutes, cars[_f.local_1f0].best_seconds, cars[_f.local_1f0].best_fraction, 0, cars[_f.local_1e4].qualifying_minutes, cars[_f.local_1e4].qualifying_seconds, cars[_f.local_1e4].qualifying_fraction) != 0) {
            cars[_f.local_1e4].qualifying_minutes = cars[_f.local_1f0].best_minutes;
            cars[_f.local_1e4].qualifying_seconds = cars[_f.local_1f0].best_seconds;
            cars[_f.local_1e4].qualifying_fraction = cars[_f.local_1f0].best_fraction;
            if (cars[_f.local_1e4].lap == 1 && teams[cars[_f.local_1e4].team].last_position >= 5) {
                cars[_f.local_1e4].qualifying_seconds = cars[_f.local_1e4].qualifying_seconds + 5;
                if (cars[_f.local_1e4].qualifying_seconds >= 0x3c) {
                    cars[_f.local_1e4].qualifying_seconds = 0;
                    (cars[_f.local_1e4].qualifying_minutes)++;
                }
            }
        }
        cars[_f.local_1e4].qualifying_minutes = 0x270f;
        cars[_f.local_1e4].qualifying_seconds = 0x270f;
        cars[_f.local_1e4].qualifying_fraction = 0x270f;
        cars[_f.local_1e4].grid_slot = _f.local_1ec - 1;
    }
    for (_f.local_1f4 = 0; _f.local_1f4 < 0x27; _f.local_1f4++) {
        *(int *)(_f.local_1d4 + _f.local_1f4 * 0xc) = cars[_f.local_1f4].qualifying_minutes;
        *(int *)(_f.local_1d0 + _f.local_1f4 * 0xc) = cars[_f.local_1f4].qualifying_seconds;
        *(int *)(_f.local_1cc + _f.local_1f4 * 0xc) = cars[_f.local_1f4].qualifying_fraction;
    }
    for (_f.local_1e4 = 0; _f.local_1e4 < 0x27; _f.local_1e4++) {
        _f.local_1e8 = 0x2710;
        _f.local_1e0 = _f.local_1e8;
        _f.local_1dc = _f.local_1e0;
        for (_f.local_1f4 = 0; _f.local_1f4 < 0x27; _f.local_1f4++) {
            if (FUN_004c3230(0, *(int *)(_f.local_1d4 + _f.local_1f4 * 0xc), *(int *)(_f.local_1d0 + _f.local_1f4 * 0xc), *(int *)(_f.local_1cc + _f.local_1f4 * 0xc), 0, _f.local_1dc, _f.local_1e0, _f.local_1e8) != 0) {
                _f.local_1f8 = _f.local_1f4;
                _f.local_1dc = *(int *)(_f.local_1d4 + _f.local_1f4 * 0xc);
                _f.local_1e0 = *(int *)(_f.local_1d0 + _f.local_1f4 * 0xc);
                _f.local_1e8 = *(int *)(_f.local_1cc + _f.local_1f4 * 0xc);
            }
        }
        cars[_f.local_1f8].grid_slot = _f.local_1e4;
        *(int *)(_f.local_1d4 + _f.local_1f8 * 0xc) = 0x2710;
        *(int *)(_f.local_1d0 + _f.local_1f8 * 0xc) = 0x2710;
        *(int *)(_f.local_1cc + _f.local_1f8 * 0xc) = 0x2710;
    }
}
