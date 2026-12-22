// MATCH: exact
// Oracle function at virtual address 0x00431780.

#include "engine.h"

extern int horsepower_range;
extern int lowest_engine_weight;
extern int engine_weight_range;
extern int lowest_horsepower;

void find_engine_ranges(void)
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
    lowest_horsepower = local_2;
    horsepower_range = local_10 - local_2;
    lowest_engine_weight = local_1;
    engine_weight_range = local_c - local_1;
}
