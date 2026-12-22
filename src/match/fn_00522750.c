// MATCH: exact
// Oracle function at virtual address 0x00522750.

#include "car.h"

extern int unused_0;
extern int unused_1;
struct block_12 { char bytes[12]; };
extern int FUN_004c3230();
extern int FUN_00522490();
extern int FUN_005226a0();
extern int memcpy();

int FUN_00522750(int param_1, int car, int other_car)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        short buffer_2;
        short local_16;
        short local_14;
        short local_12;
        short local_10;
        char pad_1[1];
        char local_d;
        int local_c;
        int buffer;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1c = FUN_00522490(car);
    if (other_car == car) {
        _f.buffer = FUN_005226a0(car, _f.local_1c);
        memcpy((int)&_f.buffer_2, _f.buffer, 0xc);
        _f.buffer_2 = 0;
        _f.local_d = 1;
    }
    else {
        _f.local_4 = FUN_00522490(other_car);
        if (_f.local_1c == -1 || (_f.local_4 < _f.local_1c && cars[car].lap == cars[other_car].lap) || (_f.local_4 > _f.local_1c && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            _f.buffer_2 = 0xffff;
        }
        else {
            _f.buffer = FUN_005226a0(car, _f.local_1c);
            _f.local_c = FUN_005226a0(other_car, _f.local_1c);
            if (*(short *)(_f.local_c) == -1 || (*(short *)(_f.local_c) + 0) != *(short *)(_f.buffer)) {
                _f.buffer_2 = 0xffff;
            }
            else {
                if (FUN_004c3230(*(short *)(_f.buffer + 2), *(short *)(_f.buffer + 4), *(short *)(_f.buffer + 6), *(short *)(_f.buffer + 8), *(short *)(_f.local_c + 2), *(short *)(_f.local_c + 4), *(short *)(_f.local_c + 6), *(short *)(_f.local_c + 8)) != 0) {
                    _f.local_d = 1;
                    _f.local_16 = *(short *)(_f.local_c + 2) - *(short *)(_f.buffer + 2);
                    _f.local_14 = *(short *)(_f.local_c + 4) - *(short *)(_f.buffer + 4);
                    _f.local_12 = *(short *)(_f.local_c + 6) - *(short *)(_f.buffer + 6);
                    _f.local_10 = *(short *)(_f.local_c + 8) - *(short *)(_f.buffer + 8);
                }
                else {
                    _f.local_d = 0;
                    _f.local_16 = *(short *)(_f.buffer + 2) - *(short *)(_f.local_c + 2);
                    _f.local_14 = *(short *)(_f.buffer + 4) - *(short *)(_f.local_c + 4);
                    _f.local_12 = *(short *)(_f.buffer + 6) - *(short *)(_f.local_c + 6);
                    _f.local_10 = *(short *)(_f.buffer + 8) - *(short *)(_f.local_c + 8);
                }
                while (_f.local_10 < 0) {
                    _f.local_10 = _f.local_10 + 0x3e8;
                    if (_f.local_12 != 0) {
                        _f.local_12--;
                    }
                }
                while (_f.local_12 < 0) {
                    _f.local_12 = _f.local_12 + 0x3c;
                    if (_f.local_14 != 0) {
                        _f.local_14--;
                    }
                }
                while (_f.local_14 < 0) {
                    _f.local_14 = _f.local_14 + 0x3c;
                    if (_f.local_16 != 0) {
                        _f.local_16--;
                    }
                }
                _f.buffer_2 = 0;
            }
        }
    }
    *(struct block_12 *)(param_1) = *(struct block_12 *)&_f.buffer_2;
    return param_1;
}
