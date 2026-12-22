// MATCH: exact
// Oracle function at virtual address 0x00487020.

#include "car.h"

extern unsigned char pole_driver;
extern unsigned char roll_length;
extern unsigned char DAT_006b1ca2;
extern unsigned char qualifying_count;

void take_grid_positions(void)
{
    int car;

    for (car = 0; car < 0x27; car = car + 1) {
        cars[car].position =
            cars[car].grid_slot;
    }
    roll_length = (unsigned char)qualifying_count;
    pole_driver = (unsigned char)DAT_006b1ca2;
}
