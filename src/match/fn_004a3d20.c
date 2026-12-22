// MATCH: exact
// Oracle function at virtual address 0x004a3d20.

#include "car.h"

extern unsigned int DAT_00638ba8;
extern int allocated_cars;
int free();

void free_race_cars(void)
{
    if ((&allocated_cars)[0] != (void *)0x0) {
        free(allocated_cars);
        DAT_00638ba8 = 0;
        allocated_cars = (int)&cars[0];
    }
}
