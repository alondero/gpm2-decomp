// MATCH: exact
// Oracle function at virtual address 0x0051f690.

#include "car.h"

extern int DAT_0054dfb0;
extern int DAT_0054e134;
extern signed char DAT_00645de0[];
extern unsigned char *DAT_00638ba8;
extern unsigned short grid_slots[];
void FUN_0051f4e0();

void FUN_0051f690(void)
{
    int car;
    int jj;

    DAT_0054dfb0 = 0;
    for (car = 0; car < 0x27; car++) {
        if (DAT_00645de0[car] == 1) {
            DAT_0054dfb0 = 1;
            DAT_0054e134 = car;
            cars[car].state = 0x85;
            cars[car].stop_counter = 0x10e;
            jj = 0x82;
            cars[car].track_position = grid_slots[jj];
            jj++;
            FUN_0051f4e0(car, 0xa);
            cars[car].laps_since_pit = 1;
            DAT_00638ba8[car * 0x606 + 0x21] = 1;
        }
    }
}
