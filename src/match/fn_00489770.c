// MATCH: exact
// Oracle function at virtual address 0x00489770.

#include "car.h"

void FUN_00489770(void)
{
    int car;

    car = 0;
    for (car = 0; car < 0x27; car = car + 1) {
        cars[car].field_57c[0] = 0xffff;
        cars[car].field_588[0] = 0xffff;
        cars[car].field_594[0] = 0xffff;
    }
}
