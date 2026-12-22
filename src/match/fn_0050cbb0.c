// MATCH: exact
// Oracle function at virtual address 0x0050cbb0.

#include "car.h"

int rand();

void FUN_0050cbb0(int param_1)
{
    int pp;

    pp = (int)&cars[param_1].tyres[cars[param_1].tyre_set];
    *(char *)(pp + 1) = 3;
    *(char *)(pp + 2) = rand() * 10 / 0x7fff + 0x23;
}
