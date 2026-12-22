// MATCH: exact
// Oracle function at virtual address 0x004bba90.

#include "chassis.h"
#include "team.h"

extern int wing_reference_angle();
extern int rand();

void set_computer_wings(void)
{
    int the_part;
    int local_8;
    int the_team;
    int the_seat;

    for (the_team = 0; the_team < 0xd; the_team++) {
        if (teams[the_team].control == 1) {
            continue;
        }
        local_8 = wing_reference_angle();
        local_8 -= teams[the_team].quality + rand() * 0xa / 0x7fff + 4;
        for (the_seat = 0; the_seat < 3; the_seat++) {
            the_part = (int)(chassis[the_team][the_seat].part);
            *(short *)(the_part + 0x18) = local_8;
            *(short *)(the_part + 0x16) = *(short *)(the_part + 0x18) - 7;
            if (*(short *)(the_part + 0x16) < 5) {
                *(short *)(the_part + 0x16) = 5;
            }
        }
    }
}
