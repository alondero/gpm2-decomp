// MATCH: exact
// Oracle function at virtual address 0x0051ef20.

#include "car.h"

int car_is_running(int car)
{
    if (cars[car].state == 0x87) {
        return 0;
    }
    if (cars[car].state == 0x82) {
        return 0;
    }
    if (cars[car].state == 0x8d) {
        return 0;
    }
    if (cars[car].state == 0x8e) {
        return 0;
    }
    return 1;
}
