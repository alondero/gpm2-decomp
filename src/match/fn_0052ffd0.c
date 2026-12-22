// MATCH: exact
// Oracle function at virtual address 0x0052ffd0.

#include "car.h"

extern unsigned char session_type;
extern char DAT_0069cf30[];
void FUN_00522da0();

void FUN_0052ffd0(int param_1, int param_2)
{
    if (param_2 != 0 && session_type == 5) {
        FUN_00522da0(DAT_0069cf30, param_1, 0, 0, param_2 / 1000, (param_2 - (param_2 / 1000) * 1000) / 100,
            cars[param_1].lap);
    }
}
