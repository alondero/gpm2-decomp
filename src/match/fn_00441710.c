// MATCH: exact
// Oracle function at virtual address 0x00441710.

#include "staff.h"

int find_mechanic(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x20; local_8++) {
        if ((char)mechanics[local_8].team == param_1) {
            return local_8;
        }
    }
    return 0xe;
}
