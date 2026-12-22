// MATCH: exact
// Oracle function at virtual address 0x00489940.

#include "car.h"

extern unsigned int DAT_00638ba8;
unsigned int FUN_00489a20(int param_1);

void FUN_00489940(int param_1)
{
    cars[param_1].fuel_capacity = FUN_00489a20(param_1);
    if ((int)cars[param_1].fuel_capacity <
        (int)((unsigned int)cars[param_1].field_510 +
        (int)cars[param_1].fuel_laps)) {
        cars[param_1].fuel_laps =
            cars[param_1].fuel_capacity;
        cars[param_1].field_510 = 0;
    }
}
