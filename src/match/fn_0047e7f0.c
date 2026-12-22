// MATCH: exact
// Oracle function at virtual address 0x0047e7f0.

#include "sponsor.h"

extern unsigned int DAT_006b742c;
extern unsigned int sponsor_order;

void sort_sponsors(void)
{
    int local_8;
    int i;
    unsigned int local_1;
    int j;
    int k;

    local_8 = 0x19;
    for (i = 0; i < 0x1a; i = i + 1) {
        (&sponsor_order)[i] = i;
    }
    for (j = 4; j >= 0; j = j - 1) {
        for (i = 0x19; i >= 0; i = i - 1) {
            if (sponsors[(&sponsor_order)[i]].wealth == j) {
                local_1 = (&sponsor_order)[i];
                for (k = i + 1; local_8 >= k; k = k + 1) {
                    (&DAT_006b742c)[k] = (&sponsor_order)[k];
                }
                (&sponsor_order)[local_8] = local_1;
                local_8 = local_8 - 1;
            }
        }
    }
}
