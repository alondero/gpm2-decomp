// MATCH: exact
// Oracle function at virtual address 0x004a3d20.

#include "car.h"

extern unsigned int DAT_00638ba8;
extern int DAT_0066e53c;
int free();

void free_race_cars(void)
{
    if ((&DAT_0066e53c)[0] != (void *)0x0) {
        free(DAT_0066e53c);
        DAT_00638ba8 = 0;
        DAT_0066e53c = (int)&cars[0];
    }
}
