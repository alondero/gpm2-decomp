// MATCH: exact
// Oracle function at virtual address 0x00511840.

#include "car.h"
#include "driver.h"

extern short focus_car;
int FUN_0049d630(void);

void set_race_slider(unsigned int setting, int value)
{
    unsigned char *pit_wish;
    int this_quickness;
    int local_c;

    pit_wish = (unsigned char *)((int)&cars[focus_car].pit_wish);
    this_quickness = 0;
    if (value < 0) {
        value = 0;
    }
    (&cars[focus_car].pace)[setting] = value;
    if (*pit_wish != 100) {
        local_c = (int)cars[focus_car].pace;
        if (local_c < cars[focus_car].fuel_mix) {
            local_c = (int)cars[focus_car].fuel_mix;
        }
        if (local_c < cars[focus_car].tyre_use) {
            local_c = (int)cars[focus_car].tyre_use;
        }
        this_quickness = (int)drivers[cars[focus_car].driver].experience < (int)drivers[cars[focus_car].driver].quickness ? (int)drivers[cars[focus_car].driver].experience : (int)drivers[cars[focus_car].driver].quickness;
        this_quickness = this_quickness * 3;
        this_quickness = this_quickness + 0x17;
        if ((this_quickness < local_c) && ((int)(unsigned int)*pit_wish < this_quickness)) {
            *pit_wish = local_c - this_quickness;
        }
    }
    FUN_0049d630((int)focus_car);
}
