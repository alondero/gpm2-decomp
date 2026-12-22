// MATCH: exact
// Oracle function at virtual address 0x004fb070.

#include "car.h"

extern unsigned int DAT_0058a5f8;
int FUN_004fb150(int param_1);
int FUN_00516ca0(int param_1);

void FUN_004fb070(char param_1)
{
    if (param_1 != -1) {
        cars[DAT_0058a5f8].tyres[0].condition = 100;
        cars[DAT_0058a5f8].tyres[0].laps = 0;
        if (param_1 == 0) {
            cars[DAT_0058a5f8].tyres[0].compound = 9;
        }
        else {
            cars[DAT_0058a5f8].tyres[0].compound = 6;
        }
        cars[DAT_0058a5f8].tyre_set = 0;
        FUN_00516ca0(DAT_0058a5f8);
    }
    FUN_004fb150(1);
}
