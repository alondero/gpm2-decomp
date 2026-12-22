// MATCH: exact
// Oracle function at virtual address 0x00464eb0.

#include "chassis.h"

unsigned int car_has_no_parts(int team, int seat)
{
    int the_index;
    short *this_cursor;

    the_index = 0;
    this_cursor = (short *)((int)(chassis[team][seat].part) + 0x2e);
    for (; the_index < 0x13; the_index = the_index + 1) {
        if (*this_cursor++ != 0) {
            return 0;
        }
    }
    return 1;
}
