// MATCH: exact
// Oracle function at virtual address 0x004d14f0.

#include "chassis.h"

int FUN_004417d0(unsigned int param_1, unsigned int param_2);

unsigned int FUN_004d14f0(int param_1)
{
    if (FUN_004417d0(param_1, 2) == 0) {
        return 0;
    }
    if (chassis[param_1][2].season_built < 0) {
        return 0;
    }
    if ((unsigned int)chassis[param_1][2].field_88 == 0) {
        return 0;
    }
    return 1;
}
