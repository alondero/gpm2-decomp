// MATCH: exact
// Oracle function at virtual address 0x004752c0.

#include "team.h"

int memset();

void add_to_ledger(int param_1, int param_2, int param_3)
{
    if (param_2 <= 2) {
        if (param_2 == 1) {
            memset(((char *)&teams[param_1]) + 0xa6a, 0, 0x80);
        }
        memset(((char *)&teams[param_1]) + 0x9ea, 0, 0x80);
    }
    else {
        teams[param_1].race_ledger[param_2] =
            teams[param_1].race_ledger[param_2] + param_3;
        teams[param_1].year_ledger[param_2] =
            teams[param_1].year_ledger[param_2] + param_3;
    }
}
