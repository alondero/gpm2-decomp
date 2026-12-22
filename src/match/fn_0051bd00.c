// MATCH: exact
// Oracle function at virtual address 0x0051bd00.

#include "car.h"

int FUN_0051bd00(int param_1)
{
    int pp;
    int mm;

    pp = 0;
    for (pp = 0; pp < 3; pp++) {
        mm = param_1 * 3 + pp;
        if (cars[mm].status < 8) {
            return pp;
        }
    }
    return 0;
}
