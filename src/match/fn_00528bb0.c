// MATCH: exact
// Oracle function at virtual address 0x00528bb0.

#include "car.h"

void FUN_00528bb0(int car)
{
    if (cars[car].stop_counter == 0) {
        cars[car].stop_counter = 1;
    }
    if (cars[car].stop_counter < 0) {
        cars[car].stop_counter = 0x2f;
    }
    if (cars[car].stop_counter > 0xc8) {
        cars[car].stop_counter = 0xc8;
    }
}
