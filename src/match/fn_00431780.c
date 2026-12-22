// MATCH: exact
// Oracle function at virtual address 0x00431780.

#include "engine.h"

extern int DAT_006909e8;
extern int DAT_006909ec;
extern int DAT_006909f0;
extern int DAT_006909f4;

void FUN_00431780(void)
{
    int local_1;
    int local_c;
    int n;
    int local_2;
    int local_10;

    n = 0;
    local_2 = 0x2710;
    local_10 = 0;
    local_1 = 0x2710;
    local_c = 0;
    for (; n < 0x10; n++) {
        local_10 = engines[n].horsepower > local_10 ? engines[n].horsepower : local_10;
        local_2 = engines[n].horsepower < local_2 ? engines[n].horsepower : local_2;
        local_c = engines[n].weight > local_c ? engines[n].weight : local_c;
        local_1 = engines[n].weight < local_1 ? engines[n].weight : local_1;
    }
    DAT_006909f4 = local_2;
    DAT_006909e8 = local_10 - local_2;
    DAT_006909ec = local_1;
    DAT_006909f0 = local_c - local_1;
}
