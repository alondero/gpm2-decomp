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
    int buffer;
    int the_split_record;

    this_split = last_split_passed(car);
    if (other_car == car) {
        buffer = split_time(car, this_split);
        memcpy((int)&lap_time_j.unknown_00, buffer, 0xc);
        lap_time_j.unknown_00 = 0;
        lap_time_j.is_clean = 1;
    }
    else {
        split_8 = last_split_passed(other_car);
        if (this_split == -1 || (split_8 < this_split && cars[car].lap == cars[other_car].lap) || (split_8 > this_split && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            lap_time_j.unknown_00 = 0xffff;
        }
        else {
            buffer = split_time(car, this_split);
            the_split_record = split_time(other_car, this_split);
            if (*(short *)(the_split_record) == -1 || (*(short *)(the_split_record)) != *(short *)(buffer)) {
                lap_time_j.unknown_00 = 0xffff;
            }
            else {
                if (time_is_faster(*(short *)(buffer + 2), *(short *)(buffer + 4), *(short *)(buffer + 6), *(short *)(buffer + 8), *(short *)(the_split_record + 2), *(short *)(the_split_record + 4), *(short *)(the_split_record + 6), *(short *)(the_split_record + 8)) != 0) {
                    lap_time_j.is_clean = 1;
                    lap_time_j.hours = *(short *)(the_split_record + 2) - *(short *)(buffer + 2);
                    lap_time_j.minutes = *(short *)(the_split_record + 4) - *(short *)(buffer + 4);
                    lap_time_j.seconds = *(short *)(the_split_record + 6) - *(short *)(buffer + 6);
                    lap_time_j.fraction = *(short *)(the_split_record + 8) - *(short *)(buffer + 8);
                }
                else {
                    lap_time_j.is_clean = 0;
                    lap_time_j.hours = *(short *)(buffer + 2) - *(short *)(the_split_record + 2);
                    lap_time_j.minutes = *(short *)(buffer + 4) - *(short *)(the_split_record + 4);
                    lap_time_j.seconds = *(short *)(buffer + 6) - *(short *)(the_split_record + 6);
                    lap_time_j.fraction = *(short *)(buffer + 8) - *(short *)(the_split_record + 8);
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
