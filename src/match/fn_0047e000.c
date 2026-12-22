// MATCH: exact
// Oracle function at virtual address 0x0047e000.

#include "team.h"

extern unsigned char DAT_0069ed20;

int FUN_0047e000(int param_1)
{
    int local_c;
    int local_8;

    for (local_c = 0, local_8 = 0; local_c < 0x1e; local_c++) {
        if (teams[param_1].sponsor[local_c] != 0xff) {
            local_8 = local_8 + teams[param_1].sponsor_value[local_c];
        }
    }
    return local_8;
}
