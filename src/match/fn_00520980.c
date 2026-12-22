// MATCH: exact
// Oracle function at virtual address 0x00520980.

#include "car.h"

extern int DAT_0069eb3b[];
int FUN_00514530();

void FUN_00520980(int param_1)
{
    if (*(unsigned char *)&DAT_0069eb3b[cars[param_1].team * 926] == 0) {
        cars[param_1].fuel_laps = FUN_00514530(param_1);
    }
}
