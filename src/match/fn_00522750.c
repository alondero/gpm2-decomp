// MATCH: exact
// Oracle function at virtual address 0x00522750.

#include "car.h"

extern int unused_0;
extern int unused_1;
struct block_12 { char bytes[12]; };
extern int time_is_faster();
extern int last_split_passed();
extern int split_time();
extern int memcpy();

int gap_between_cars(int param_1, int car, int other_car)
{
#pragma pack(push, 1)
    struct {
        int split;
        short buffer_2;
        short local_16;
        short local_14;
        short local_12;
        short local_10;
        char pad_1[1];
        char local_d;
        int local_c;
        int buffer;
        int split_2;
    } _f;
#pragma pack(pop)

    _f.split = last_split_passed(car);
    if (other_car == car) {
        _f.buffer = split_time(car, _f.split);
        memcpy((int)&_f.buffer_2, _f.buffer, 0xc);
        _f.buffer_2 = 0;
        _f.local_d = 1;
    }
    else {
        _f.split_2 = last_split_passed(other_car);
        if (_f.split == -1 || (_f.split_2 < _f.split && cars[car].lap == cars[other_car].lap) || (_f.split_2 > _f.split && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            _f.buffer_2 = 0xffff;
        }
        else {
            _f.buffer = split_time(car, _f.split);
            _f.local_c = split_time(other_car, _f.split);
            if (*(short *)(_f.local_c) == -1 || (*(short *)(_f.local_c) + 0) != *(short *)(_f.buffer)) {
                _f.buffer_2 = 0xffff;
            }
            else {
                if (time_is_faster(*(short *)(_f.buffer + 2), *(short *)(_f.buffer + 4), *(short *)(_f.buffer + 6), *(short *)(_f.buffer + 8), *(short *)(_f.local_c + 2), *(short *)(_f.local_c + 4), *(short *)(_f.local_c + 6), *(short *)(_f.local_c + 8)) != 0) {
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
