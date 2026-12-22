// MATCH: exact
// Oracle function at virtual address 0x00520720.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern int DAT_0069eb3b[];
int laps_to_next_stop();

void set_computer_fuel_loads()
{
    int unused;
    int the_car;

    the_car = 0;
    unused = 0;
    for (; the_car < 0x27; the_car++) {
        if (((unsigned char *)&DAT_0069eb3b[
            cars[the_car].team * 926])[0] == 0 &&
            DAT_00638ba8[the_car * 0x606 + 0x514] < 8) {
            DAT_00638ba8[the_car * 0x606 + 0x7e] = laps_to_next_stop(the_car);
        }
    }
}
