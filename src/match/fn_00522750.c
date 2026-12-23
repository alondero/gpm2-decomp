// MATCH: exact
// Oracle function at virtual address 0x00522750.

#include "car.h"
#include "lap.h"

extern int time_is_faster();
extern int last_split_passed();
extern int split_time();
extern int memcpy();

struct lap_time gap_between_cars(int car, int other_car)
{
    struct lap_time lap_time_j;
    int this_split;
    int split_8;
    struct lap_time *own_split;
    struct lap_time *other_split_9;

    this_split = last_split_passed(car);
    if (other_car == car) {
        own_split = split_time(car, this_split);
        memcpy((int)&lap_time_j, own_split, 0xc);
        lap_time_j.unknown_00 = 0;
        lap_time_j.is_clean = 1;
    }
    else {
        split_8 = last_split_passed(other_car);
        if (this_split == -1 || (split_8 < this_split && cars[car].lap == cars[other_car].lap) || (split_8 > this_split && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            lap_time_j.unknown_00 = 0xffff;
        }
        else {
            own_split = split_time(car, this_split);
            other_split_9 = split_time(other_car, this_split);
            if (other_split_9->unknown_00 == -1 || (other_split_9->unknown_00) != own_split->unknown_00) {
                lap_time_j.unknown_00 = 0xffff;
            }
            else {
                if (time_is_faster(own_split->hours, own_split->minutes, own_split->seconds, own_split->fraction, other_split_9->hours, other_split_9->minutes, other_split_9->seconds, other_split_9->fraction) != 0) {
                    lap_time_j.is_clean = 1;
                    lap_time_j.hours = other_split_9->hours - own_split->hours;
                    lap_time_j.minutes = other_split_9->minutes - own_split->minutes;
                    lap_time_j.seconds = other_split_9->seconds - own_split->seconds;
                    lap_time_j.fraction = other_split_9->fraction - own_split->fraction;
                }
                else {
                    lap_time_j.is_clean = 0;
                    lap_time_j.hours = own_split->hours - other_split_9->hours;
                    lap_time_j.minutes = own_split->minutes - other_split_9->minutes;
                    lap_time_j.seconds = own_split->seconds - other_split_9->seconds;
                    lap_time_j.fraction = own_split->fraction - other_split_9->fraction;
                }
                while (lap_time_j.fraction < 0) {
                    lap_time_j.fraction = lap_time_j.fraction + 0x3e8;
                    if (lap_time_j.seconds != 0) {
                        lap_time_j.seconds--;
                    }
                }
                while (lap_time_j.seconds < 0) {
                    lap_time_j.seconds = lap_time_j.seconds + 0x3c;
                    if (lap_time_j.minutes != 0) {
                        lap_time_j.minutes--;
                    }
                }
                while (lap_time_j.minutes < 0) {
                    lap_time_j.minutes = lap_time_j.minutes + 0x3c;
                    if (lap_time_j.hours != 0) {
                        lap_time_j.hours--;
                    }
                }
                lap_time_j.unknown_00 = 0;
            }
        }
    }
    return lap_time_j;
}
