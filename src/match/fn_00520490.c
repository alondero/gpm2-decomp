// MATCH: exact
// Oracle function at virtual address 0x00520490.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern unsigned int DAT_00638ba8;

void FUN_00520490(unsigned int param_1, int car)
{
#pragma pack(push, 1)
    struct {
        int bVar1;
        int sample;
        int aiStack_7c [5];
        int aiStack_68 [5];
        int aiStack_54 [5];
        int aiStack_40 [5];
        int aiStack_2c [5];
        int aiStack_18 [5];
    } _f;
#pragma pack(pop)

    for (_f.sample = 0; _f.sample < 5; _f.sample = _f.sample + 1) {
        _f.aiStack_7c[_f.sample] = 0;
        _f.aiStack_68[_f.sample] = 0;
        _f.aiStack_54[_f.sample] = 0;
        _f.aiStack_40[_f.sample] = 0;
        _f.aiStack_2c[_f.sample] = 0;
        _f.aiStack_18[_f.sample] = 0;
    }
    for (_f.sample = 0; _f.sample < 0x118; _f.sample = _f.sample + 1) {
        if ((0 < cars[car].best_speed[_f.sample]) &&
            (0 < cars[car].lap_speed[_f.sample])) {
            _f.bVar1 = cars[car].best_zone[_f.sample];
            _f.aiStack_7c[_f.bVar1] =
                _f.aiStack_7c[_f.bVar1] + (int)*(unsigned char *)((char *)(car * 0x606 + DAT_00638ba8 + 0x19a) + _f.sample);
            _f.aiStack_54[_f.bVar1] = _f.aiStack_54[_f.bVar1] + 1;
            _f.bVar1 = cars[car].lap_zone[_f.sample];
            _f.aiStack_68[_f.bVar1] =
                _f.aiStack_68[_f.bVar1] + (int)*(unsigned char *)((char *)(car * 0x606 + DAT_00638ba8 + 0x82) + _f.sample);
            _f.aiStack_40[_f.bVar1] = _f.aiStack_40[_f.bVar1] + 1;
        }
    }
    for (_f.sample = 0; _f.sample < 5; _f.sample = _f.sample + 1) {
        if (0 < _f.aiStack_54[_f.sample]) {
            _f.aiStack_2c[_f.sample] = _f.aiStack_7c[_f.sample] / _f.aiStack_54[_f.sample];
        }
        if (0 < _f.aiStack_40[_f.sample]) {
            _f.aiStack_18[_f.sample] = _f.aiStack_68[_f.sample] / _f.aiStack_40[_f.sample];
        }
    }
    for (_f.sample = 0x109; _f.sample < 0x10e; _f.sample = _f.sample + 1) {
        cars[car].lap_zone[_f.sample] = _f.aiStack_18[_f.sample - 0x109];
        cars[car].best_zone[_f.sample] = _f.aiStack_2c[_f.sample - 0x109];
    }
}
