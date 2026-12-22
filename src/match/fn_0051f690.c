// MATCH: exact
// Oracle function at virtual address 0x0051f690.

#include "car.h"

extern int car_is_stalled_on_grid;
extern int stalled_grid_car;
extern signed char car_has_stalled[];
extern unsigned char *DAT_00638ba8;
extern unsigned short grid_slots[];
void put_car_in_pit();

void return_stalled_car(void)
{
    int car;
    int jj;

    car_is_stalled_on_grid = 0;
    for (car = 0; car < 0x27; car++) {
        if (car_has_stalled[car] == 1) {
            car_is_stalled_on_grid = 1;
            stalled_grid_car = car;
            cars[car].state = 0x85;
            cars[car].stop_counter = 0x10e;
            jj = 0x82;
            cars[car].track_position = grid_slots[jj];
            jj++;
            put_car_in_pit(car, 0xa);
            cars[car].laps_since_pit = 1;
            DAT_00638ba8[car * 0x606 + 0x21] = 1;
        }
    }
}
