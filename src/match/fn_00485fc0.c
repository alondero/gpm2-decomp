// MATCH: exact
// Oracle function at virtual address 0x00485fc0.

#include "car.h"

extern short car_count;

unsigned int FUN_00485fc0(int car)
{
    if ((car < 0) || (car_count < car)) {
        return 0;
    }
    if (cars[car].state == 0x87) {
        return 0;
    }
    if (cars[car].state == 0x82) {
        return 0;
    }
    if (cars[car].state == 0x8d) {
        return 0;
    }
    if (cars[car].state == 0x13) {
        return 0;
    }
    if (cars[car].state == 0x8e) {
        return 0;
    }
    return 1;
}
