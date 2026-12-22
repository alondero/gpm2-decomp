// MATCH: exact
// Oracle function at virtual address 0x0049a8f0.

#include "car.h"

void record_split_time(int car, int split)
{
    unsigned short *local_8;
    switch(split) {
    case 0:
        local_8 = (unsigned short *)((int)cars[car].time_at_line);
        break;
    case 1:
        local_8 = (unsigned short *)((int)cars[car].time_at_split_1);
        break;
    case 2:
        local_8 = (unsigned short *)((int)cars[car].time_at_split_2);
        break;
    }
    *local_8 = (unsigned short)cars[car].lap;
    local_8[1] = cars[car].race_hours;
    local_8[2] = cars[car].race_minutes;
    local_8[3] = cars[car].race_seconds;
    local_8[4] = cars[car].race_fraction;
    cars[car].last_split = (unsigned char)split;
    cars[car].last_split = 0;
}
