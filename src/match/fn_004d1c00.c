// MATCH: exact
// Oracle function at virtual address 0x004d1c00.

#include "track.h"
#include "chassis.h"
#include "driver.h"

extern unsigned char DAT_006b4809;
int find_driver(unsigned int team, unsigned int seat);
unsigned int FUN_004d1cb0(unsigned int param_1, int second, int param_3);

void FUN_004d1c00(int team, int seat)
{
    int value_4;
    int the_index;
    int this_loop;

    the_index = find_driver(team, seat);
    if (the_index-- != 0) {
        value_4 = (char)drivers[the_index].quickness;
        for (this_loop = 0; this_loop < 4; this_loop = this_loop + 1) {
            (&DAT_006b4809)[(seat + 0) * 0x90 + team * 0x1b0 + this_loop] =
                FUN_004d1cb0(current_track.suspension, value_4, this_loop);
        }
    }
}
