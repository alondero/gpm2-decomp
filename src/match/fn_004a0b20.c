// MATCH: exact
// Oracle function at virtual address 0x004a0b20.

#include "car.h"

extern short car_count;
extern short track_points;

void FUN_004a0b20(int car, unsigned short *param_2)
{
    struct {
        int car;
        int local_18;
        int local_14;
        int other_car;
        int car_3;
        int local_8;
    } s;

    if (car_count - 1 == car) {
        s.car_3 = 0;
    }
    else {
        s.car_3 = car + 1;
    }
    if (car == 0) {
        s.car = car_count - 1;
    }
    else {
        s.car = car - 1;
    }
    s.local_18 = 0x7fff;
    s.local_8 = -0x7fff;
    for (s.other_car = 0; s.other_car < (&car_count)[0]; s.other_car = s.other_car + 1) {
        if (s.other_car != car) {
            s.local_14 = (int)cars[s.other_car].track_position -
                (int)cars[car].track_position;
            if (s.local_14 < 0) {
                s.local_14 = s.local_14 + track_points;
            }
            if (s.local_18 > (s.local_14 + 0)) {
                s.local_18 = s.local_14;
                s.car_3 = s.other_car;
            }
            if (s.local_8 < (s.local_14 + 0)) {
                s.local_8 = s.local_14;
                s.car = s.other_car;
            }
        }
    }
    *param_2 = (short)s.car_3;
    param_2[1] = (short)s.car;
}
