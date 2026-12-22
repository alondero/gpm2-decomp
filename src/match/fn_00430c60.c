// MATCH: exact
// Oracle function at virtual address 0x00430c60.

#include "engine.h"

void FUN_00430c60(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        engines[local_8].field_16 = 1000;
    }
    engines[0].field_16 = 0x5dc;
    engines[6].field_16 = 0x578;
    engines[11].field_16 = 0x514;
    engines[2].field_16 = 0x514;
    engines[12].field_16 = 0x514;
    engines[13].field_16 = 0x514;
    engines[8].field_16 = 0x44c;
}
