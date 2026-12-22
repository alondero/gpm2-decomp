// MATCH: exact
// Oracle function at virtual address 0x004fb070.

#include "car.h"

extern unsigned int testing_car;
int FUN_004fb150(int redraw);
int FUN_00516ca0(int record);

void FUN_004fb070(char param_1)
{
    if (param_1 != -1) {
        cars[testing_car].tyres[0].condition = 100;
        cars[testing_car].tyres[0].laps = 0;
        if (param_1 == 0) {
            cars[testing_car].tyres[0].compound = 9;
        }
        else {
            cars[testing_car].tyres[0].compound = 6;
        }
        cars[testing_car].tyre_set = 0;
        FUN_00516ca0(testing_car);
    }
    FUN_004fb150(1);
}
