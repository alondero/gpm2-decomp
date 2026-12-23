// MATCH: exact
// Oracle function at virtual address 0x004a0b20.

#include "car.h"

extern short car_count;
extern short track_points;

void find_cars_around(int car, unsigned short *param_2)
{
    int local_8;
    int other_car_7;
    int local_18;
    int car_3;
    int track_position;
    int the_car;

    if (car_count - 1 == car) {
        car_3 = 0;
    }
    else {
        car_3 = car + 1;
    }
    if (car == 0) {
        the_car = car_count - 1;
    }
    else {
        the_car = car - 1;
    }
    local_18 = 0x7fff;
    local_8 = -0x7fff;
    for (other_car_7 = 0; other_car_7 < car_count; other_car_7 = other_car_7 + 1) {
        if (other_car_7 != car) {
            track_position = (int)cars[other_car_7].track_position -
                (int)cars[car].track_position;
            if (track_position < 0) {
                track_position = track_position + track_points;
            }
            if (local_18 > track_position) {
                local_18 = track_position;
                car_3 = other_car_7;
            }
            if (local_8 < track_position) {
                local_8 = track_position;
                the_car = other_car_7;
            }
        }
    }
    *param_2 = (short)car_3;
    param_2[1] = (short)the_car;
}
