// MATCH: exact
// Oracle function at virtual address 0x0050cbb0.

#include "car.h"

int rand();

void wear_in_tyres(int car)
{
    int tyres;

    tyres = (int)&cars[car].tyres[cars[car].tyre_set];
    *(char *)(tyres + 1) = 3;
    *(char *)(tyres + 2) = rand() * 10 / 0x7fff + 0x23;
}
