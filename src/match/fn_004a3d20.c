// MATCH: exact
// Oracle function at virtual address 0x004a3d20.

#include "car.h"

extern int allocated_cars;
int free();

void free_race_cars(void)
{
    if (allocated_cars != (void *)0x0) {
        free(allocated_cars);
        *(int *)&cars = 0;
        allocated_cars = (int)&cars[0];
    }
}
