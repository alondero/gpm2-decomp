// MATCH: exact
// Oracle function at virtual address 0x004d1570.

#include "team.h"

unsigned int FUN_004d14f0(int param_1);

void FUN_004d1570(int param_1)
{
    if (FUN_004d14f0(param_1) != 0) {
        teams[param_1].engine_test_laps = 200;
    }
    else {
        teams[param_1].engine_test_laps = 0;
    }
}
