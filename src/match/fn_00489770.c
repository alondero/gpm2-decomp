// MATCH: exact
// Oracle function at virtual address 0x00489770.

#include "car.h"

void FUN_00489770(void)
{
    int local_8;

    local_8 = 0;
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        cars[local_8].field_57c[0] = 0xffff;
        cars[local_8].field_588[0] = 0xffff;
        cars[local_8].field_594[0] = 0xffff;
    }
}
