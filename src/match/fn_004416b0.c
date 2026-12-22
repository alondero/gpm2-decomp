// MATCH: exact
// Oracle function at virtual address 0x004416b0.

#include "staff.h"

int find_engineer(int param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x20; local_8++) {
        if ((char)engineers[local_8].team == param_1) {
            return local_8;
        }
    }
    return 0xe;
}
