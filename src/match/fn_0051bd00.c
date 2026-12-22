// MATCH: exact
// Oracle function at virtual address 0x0051bd00.

#include "car.h"

int FUN_0051bd00(int param_1)
{
    int i;
    int this_car;

    i = 0;
    for (i = 0; i < 3; i++) {
        this_car = param_1 * 3 + i;
        if (cars[this_car].status < 8) {
            return i;
        }
    }
    return 0;
}
