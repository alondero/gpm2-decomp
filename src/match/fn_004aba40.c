// MATCH: exact
// Oracle function at virtual address 0x004aba40.

#include "car.h"

unsigned char car_is_in_pits(int car)
{
    if (((int)cars[car].state == 0x84) ||
        ((int)cars[car].state == 0x85) ||
        ((int)cars[car].state == 0x86)) {
        return 1;
    }
    else {
        return 0;
    }
}
