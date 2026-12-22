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
    struct {
        int loop;
        int value;
        int index;
    } s;

    s.index = find_driver(team, seat);
    if (s.index-- != 0) {
        s.value = (char)drivers[s.index].quickness;
        for (s.loop = 0; s.loop < 4; s.loop = s.loop + 1) {
            (&DAT_006b4809)[(seat + 0) * 0x90 + team * 0x1b0 + s.loop] =
                FUN_004d1cb0(current_track.suspension, s.value, s.loop);
        }
    }
}
