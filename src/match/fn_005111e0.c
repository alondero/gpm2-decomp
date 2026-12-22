// MATCH: exact
// Oracle function at virtual address 0x005111e0.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern short minimum_weight;
char setup_is_extreme();

int setup_penalty(int car)
{
    int the_first;
    unsigned char *this_row;
    int diff_2;
    int the_second;
    int the_byte;

    the_first = cars[car].driver;
    the_second = cars[car].team;
    the_byte = cars[car].seat;
    this_row = chassis[the_second][the_byte].part;
    if (teams[the_second].control != 1) {
        return 0;
    }
    if (setup_is_extreme(car) == 1) {
        return 0x1f4;
    }
    diff_2 = *(short *)(this_row + 0x74) - minimum_weight;
    if (diff_2 > 0xc8) {
        return diff_2 / 10 + 0x96;
    }
    return 0;
}
