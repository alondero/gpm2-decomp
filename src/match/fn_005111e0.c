// MATCH: exact
// Oracle function at virtual address 0x005111e0.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_006b4780[];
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
    the_byte = DAT_00638ba8[car * 0x606 + 0x26];
    this_row = &DAT_006b4780[the_second * 432 + the_byte * 144];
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
