// MATCH: exact
// Oracle function at virtual address 0x00417310.

#include "team.h"

int FUN_00417310(int param_1, int param_2)
{
    unsigned char *entry;

    entry = &teams[param_1].driver_talks[param_2];
    if (!((int)*entry < 5)) {
        return 0;
    }
    else {
        return 1;
    }
}
