// MATCH: exact
// Oracle function at virtual address 0x004c0ca0.

#include "driver.h"
#include "team.h"

extern unsigned char DAT_006adb24;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

void FUN_004c0ca0(void)
{
    struct {
        int loop;
        int first;
        int second;
    } frame;

    for (frame.loop = 0; frame.loop < 0xd; frame.loop = frame.loop + 1) {
        if (teams[frame.loop].control == 0) {
            frame.first = FUN_004417d0(frame.loop, 2) - 1;
            if (0 <= frame.first) {
                frame.second = FUN_004417d0(frame.loop, 1) - 1;
                if ((0 <= frame.second) &&
                    (drivers[frame.second].salary < *(unsigned int *)(&DAT_006adb24 + frame.first * 0xae))) {
                    drivers[frame.second].seat = 2;
                    drivers[frame.first].seat = 1;
                }
            }
            frame.first = FUN_004417d0(frame.loop, 1) - 1;
            if (0 <= frame.first) {
                frame.second = FUN_004417d0(frame.loop, 0) - 1;
                if ((0 <= frame.second) &&
                    (drivers[frame.second].salary < *(unsigned int *)(&DAT_006adb24 + frame.first * 0xae))) {
                    drivers[frame.second].seat = 1;
                    drivers[frame.first].seat = 0;
                }
            }
            frame.first = FUN_004417d0(frame.loop, 2) - 1;
            if (0 <= frame.first) {
                frame.second = FUN_004417d0(frame.loop, 1) - 1;
                if ((0 <= frame.second) &&
                    (drivers[frame.second].salary < *(unsigned int *)(&DAT_006adb24 + frame.first * 0xae))) {
                    drivers[frame.second].seat = 2;
                    drivers[frame.first].seat = 1;
                }
            }
        }
    }
    for (frame.second = 0; frame.second < 0x4e; frame.second = frame.second + 1) {
        if ((((0x30 < drivers[frame.second].contract_races) ||
            (drivers[frame.second].contract_races < 0)) ||
            (0x30 < drivers[frame.second].contract_races_left)) ||
            (drivers[frame.second].contract_races_left < 0)) {
            drivers[frame.second].contract_races_left = 0x30;
            drivers[frame.second].contract_races = drivers[frame.second].contract_races_left;
        }
    }
}
