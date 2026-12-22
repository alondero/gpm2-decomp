// MATCH: exact
// Oracle function at virtual address 0x004d1630.

#include "team.h"

int rand();

void FUN_004d1630(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (teams[local_8].control != 2) {
            teams[local_8].tyre_haggle = (rand() * 10) / 0x7fff - 5;
            teams[local_8].fuel_haggle = (rand() * 10) / 0x7fff - 5;
            teams[local_8].parts_haggle = (rand() * 10) / 0x7fff - 5;
            teams[local_8].security_haggle = (rand() * 10) / 0x7fff - 5;
        }
    }
}
