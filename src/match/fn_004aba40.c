// MATCH: exact
// Oracle function at virtual address 0x004aba40.

#include "car.h"

unsigned char FUN_004aba40(int param_1)
{
    if (((int)cars[param_1].state == 0x84) ||
        ((int)cars[param_1].state == 0x85) ||
        ((int)cars[param_1].state == 0x86)) {
        return 1;
    }
    else {
        return 0;
    }
}
