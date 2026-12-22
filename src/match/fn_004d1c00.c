// MATCH: exact
// Oracle function at virtual address 0x004d1c00.

#include "track.h"
#include "chassis.h"
#include "driver.h"

extern unsigned char DAT_006b4809;
int find_driver(unsigned int team, unsigned int seat);
unsigned int ideal_suspension(unsigned int suspension, int quickness, int corner);

void set_ideal_suspension(int team, int seat)
{
    int value_4;
    int the_index;
    int this_loop;

    the_index = find_driver(team, seat);
    if (the_index-- != 0) {
        value_4 = (char)drivers[the_index].quickness;
        for (this_loop = 0; this_loop < 4; this_loop = this_loop + 1) {
            (&DAT_006b4809)[(seat + 0) * 0x90 + team * 0x1b0 + this_loop] =
                ideal_suspension(current_track.suspension, value_4, this_loop);
        }
    }
}
