// MATCH: exact
// Oracle function at virtual address 0x00487020.

#include "car.h"

extern unsigned char pole_driver;
extern unsigned char roll_length;
extern unsigned char DAT_006b1ca2;
extern unsigned char qualifying_count;

void FUN_00487020(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        cars[local_8].position =
            cars[local_8].grid_slot;
    }
    roll_length = (unsigned char)qualifying_count;
    pole_driver = (unsigned char)DAT_006b1ca2;
}
