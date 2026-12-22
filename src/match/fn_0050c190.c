// MATCH: exact
// Oracle function at virtual address 0x0050c190.

#include "car.h"
#include "driver.h"

int FUN_004417d0();
void FUN_0050c2f0();

void FUN_0050c190(int param_1)
{
    if (drivers[param_1].seat == 2) {
        param_1 = 0x4e;
    } else {
        param_1 = FUN_004417d0(drivers[param_1].team, 2);
        if (param_1 != 0) {
            cars[param_1].driver = (short)(param_1 - 1);
        } else {
            cars[param_1].driver = 0x4e;
        }
    }
    if (param_1 == 0x4e) {
        return;
    }
    cars[param_1].driver = (short)param_1;
    cars[param_1].qualifying_minutes = 0x270f;
    cars[param_1].qualifying_seconds = 0x270f;
    cars[param_1].qualifying_fraction = 0x270f;
    cars[param_1].grid_slot = 0;
    FUN_0050c2f0();
}
