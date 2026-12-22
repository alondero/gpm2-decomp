// MATCH: exact
// Oracle function at virtual address 0x00522da0.

#include "car.h"

int FUN_00522e30();

int FUN_00522da0(int param_1, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap, int param_8)
{
    short buffer[13];

    buffer[0] = car;
    buffer[1] = cars[car].driver;
    buffer[2] = cars[car].team;
    buffer[3] = race_hours;
    buffer[4] = race_minutes;
    buffer[5] = race_seconds;
    buffer[6] = race_fraction;
    buffer[7] = lap;
    return FUN_00522e30(param_1, buffer);
}
