// MATCH: exact
// Oracle function at virtual address 0x00522750.

#include "car.h"
#include "lap.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int time_is_faster();
extern int last_split_passed();
extern int split_time();
extern int memcpy();

int gap_between_cars(int gap, int car, int other_car)
{
    struct {
        int buffer;
        int split_2;
    } packet_2;
    struct lap_time lap_time_j;
    int the_split_record;
    int this_split;

    this_split = last_split_passed(car);
    if (other_car == car) {
        packet_2.buffer = split_time(car, this_split);
        memcpy((int)&lap_time_j.unknown_00, packet_2.buffer, 0xc);
        lap_time_j.unknown_00 = 0;
        lap_time_j.is_clean = 1;
    }
    else {
        packet_2.split_2 = last_split_passed(other_car);
        if (this_split == -1 || (packet_2.split_2 < this_split && cars[car].lap == cars[other_car].lap) || (packet_2.split_2 > this_split && cars[car].lap - 1 == cars[other_car].lap) || cars[car].lap - 1 > cars[other_car].lap) {
            lap_time_j.unknown_00 = 0xffff;
        }
        else {
            packet_2.buffer = split_time(car, this_split);
            the_split_record = split_time(other_car, this_split);
            if (*(short *)(the_split_record) == -1 || (*(short *)(the_split_record) + 0) != *(short *)(packet_2.buffer)) {
                lap_time_j.unknown_00 = 0xffff;
            }
            else {
                if (time_is_faster(*(short *)(packet_2.buffer + 2), *(short *)(packet_2.buffer + 4), *(short *)(packet_2.buffer + 6), *(short *)(packet_2.buffer + 8), *(short *)(the_split_record + 2), *(short *)(the_split_record + 4), *(short *)(the_split_record + 6), *(short *)(the_split_record + 8)) != 0) {
                    lap_time_j.is_clean = 1;
                    lap_time_j.hours = *(short *)(the_split_record + 2) - *(short *)(packet_2.buffer + 2);
                    lap_time_j.minutes = *(short *)(the_split_record + 4) - *(short *)(packet_2.buffer + 4);
                    lap_time_j.seconds = *(short *)(the_split_record + 6) - *(short *)(packet_2.buffer + 6);
                    lap_time_j.fraction = *(short *)(the_split_record + 8) - *(short *)(packet_2.buffer + 8);
                }
                else {
                    lap_time_j.is_clean = 0;
                    lap_time_j.hours = *(short *)(packet_2.buffer + 2) - *(short *)(the_split_record + 2);
                    lap_time_j.minutes = *(short *)(packet_2.buffer + 4) - *(short *)(the_split_record + 4);
                    lap_time_j.seconds = *(short *)(packet_2.buffer + 6) - *(short *)(the_split_record + 6);
                    lap_time_j.fraction = *(short *)(packet_2.buffer + 8) - *(short *)(the_split_record + 8);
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
    *(struct lap_time *)(gap) = lap_time_j;
    return gap;
}
