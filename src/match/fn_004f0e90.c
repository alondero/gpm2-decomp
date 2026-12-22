// MATCH: exact
// Oracle function at virtual address 0x004f0e90.

#include "supplier.h"

int rand();

void roll_tyre_quality(void)
{
    char roll;
    int i;
    char pp [12];

    pp[0] = 0;
    pp[1] = 0;
    pp[2] = 0;
    pp[3] = 0;
    pp[4] = 0;
    pp[5] = 0;
    pp[6] = 0;
    pp[7] = 0;
    pp[8] = 0;
    pp[9] = 0;
    for (i = 0; i < 4; i = i + 1) {
    choose_unique:
        roll = (char)((rand() * 10) / 0x7fff);
        if (pp[roll] == -1) goto choose_unique;
        tyre_suppliers[i].quality = (short)roll;
        pp[roll] = -1;
    }
}
