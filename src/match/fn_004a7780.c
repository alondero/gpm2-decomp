// MATCH: exact
// Oracle function at virtual address 0x004a7780.

#include "car.h"

extern int DAT_00638ba8;
extern int DAT_0066e538;
extern int DAT_0066e53c;
extern int DAT_0067d820;
int FUN_004a3cf0();
int free_race_cars();
int calloc();

void FUN_004a7780()
{
    free_race_cars();
    FUN_004a3cf0();
    DAT_00638ba8 = calloc(0x27, 0x606);
    DAT_0066e53c = (int)&cars[0];
    DAT_0067d820 = calloc(1, 0x47b80);
    DAT_0066e538 = DAT_0067d820;
}
