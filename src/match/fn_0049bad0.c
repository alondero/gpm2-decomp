// MATCH: exact
// Oracle function at virtual address 0x0049bad0.

#include "car.h"

extern short DAT_0066d26a;

void FUN_0049bad0(int param_1)
{
    int local_8;

    local_8 = 0;
    goto test;
loop:
    cars[local_8].field_010 = 0;
    local_8 = local_8 + 1;
test:
    if (local_8 < DAT_0066d26a) goto loop;
    cars[local_8].state = 0x82;
    cars[param_1].heading = 0xc;
    cars[param_1].x = param_1 * 0xc + 0x14;
    cars[param_1].y = 0x186;
}
