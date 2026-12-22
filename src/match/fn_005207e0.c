// MATCH: exact
// Oracle function at virtual address 0x005207e0.

#include "car.h"
#include "team.h"

void FUN_005207e0(int param_1)
{
    int i;
    unsigned int t;

    if (teams[cars[param_1].team].control == 0) {
        for (i = 0; i < 4; i = i + 1) {
            t = (unsigned int)cars[param_1].pit_lap[i];
            if (t == 0xff) break;
            if (cars[param_1].pit_lap[i] >
                cars[param_1].lap) break;
        }
        if ((t != 0xff) &&
            ((int)(t - cars[param_1].lap) <= 0xa)) {
            for (; i < 3; i = i + 1) {
                cars[param_1].pit_lap[i] =
                    cars[param_1].pit_lap[i + 1];
            }
            cars[param_1].pit_lap[3] = 0xff;
        }
    }
}
