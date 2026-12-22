// MATCH: exact
// Oracle function at virtual address 0x0049d1f0.

#include "chassis.h"

int gearbox_is_strong_enough(int team, int seat, int horsepower)
{
    int the_threshold;
    char *the_row;

    the_row = chassis[team][seat].part;
    the_threshold = (unsigned int)(unsigned char)the_row[2] * 0x19 + 0x294;
    if (*(short *)(the_row + 0x2a) == 6) {
        the_threshold = the_threshold + 10;
    }
    else if (*(short *)(the_row + 0x2a) == 5) {
        the_threshold = the_threshold + 0x14;
    }
    if (the_threshold < horsepower) {
        return 0;
        goto function_end;
    }
    return 1;
function_end:
    ;
}
