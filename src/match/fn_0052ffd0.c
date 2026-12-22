// MATCH: exact
// Oracle function at virtual address 0x0052ffd0.

#include "car.h"

extern unsigned char session_type;
extern char fastest_pit_times[];
void add_race_time();

void FUN_0052ffd0(int car, int param_2)
{
    if (param_2 != 0 && session_type == 5) {
        add_race_time(fastest_pit_times, car, 0, 0, param_2 / 1000, (param_2 - (param_2 / 1000) * 1000) / 100,
            cars[car].lap);
    }
}
