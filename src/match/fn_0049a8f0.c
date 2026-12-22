// MATCH: exact
// Oracle function at virtual address 0x0049a8f0.

#include "car.h"

void FUN_0049a8f0(int param_1, int param_2)
{
    unsigned short *local_8;
    switch(param_2) {
    case 0:
        local_8 = (unsigned short *)((int)cars[param_1].field_594);
        break;
    case 1:
        local_8 = (unsigned short *)((int)cars[param_1].field_57c);
        break;
    case 2:
        local_8 = (unsigned short *)((int)cars[param_1].field_588);
        break;
    }
    *local_8 = (unsigned short)cars[param_1].lap;
    local_8[1] = cars[param_1].race_hours;
    local_8[2] = cars[param_1].race_minutes;
    local_8[3] = cars[param_1].race_seconds;
    local_8[4] = cars[param_1].race_fraction;
    cars[param_1].field_5a0 = (unsigned char)param_2;
    cars[param_1].field_5a0 = 0;
}
