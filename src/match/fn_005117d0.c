// MATCH: exact
// Oracle function at virtual address 0x005117d0.

#include "transport.h"

void FUN_00511670();

void FUN_005117d0()
{
    unsigned char the_values[16];
    unsigned char the_counter;

    the_counter = 0;
    FUN_00511670(6, the_values);
    for (; the_counter < 0xd; the_counter++) {
        team_transport[the_values[the_counter]].field_5e = the_counter * 5;
    }
}
