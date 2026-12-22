// MATCH: exact
// Oracle function at virtual address 0x0049a8f0.

#include "car.h"

void FUN_0049a8f0(int car, int param_2)
{
    unsigned short *local_8;
    switch(param_2) {
    case 0:
        local_8 = (unsigned short *)((int)cars[car].field_594);
        break;
    case 1:
        local_8 = (unsigned short *)((int)cars[car].field_57c);
        break;
    case 2:
        local_8 = (unsigned short *)((int)cars[car].field_588);
        break;
    }
    *local_8 = (unsigned short)cars[car].lap;
    local_8[1] = cars[car].race_hours;
    local_8[2] = cars[car].race_minutes;
    local_8[3] = cars[car].race_seconds;
    local_8[4] = cars[car].race_fraction;
    cars[car].field_5a0 = (unsigned char)param_2;
    cars[car].field_5a0 = 0;
}
