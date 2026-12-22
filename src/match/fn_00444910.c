// MATCH: exact
// Oracle function at virtual address 0x00444910.

#include "team.h"

int FUN_004449a0(int team);
int FUN_005032e0(unsigned int team, unsigned int other_team);

void FUN_00444910(void)
{
    struct {
        int loop;
        int count;
    } frame;

    frame.count = 0;
    for (frame.loop = 0; frame.loop < 0xd; frame.loop++) {
        if (teams[frame.loop].control != 1) {
            frame.count = FUN_004449a0(frame.loop);
            if (frame.count == 0) {
                return;
            }
            FUN_005032e0(frame.loop, frame.count);
            frame.count++;
        }
    }
}
