// MATCH: exact
// Oracle function at virtual address 0x004f9db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "chassis.h"
#include "driver.h"

extern int unused_0;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern char DAT_006adb8b;
extern char DAT_006b47fa;
extern unsigned char DAT_006b4808;
extern short player_team;
int find_driver(unsigned int param_1, unsigned int param_2);

int FUN_004f9db0(int param_1)
{
    struct {
        int loop;
        int candidate;
        int result;
    } frame;

    frame.loop = 0;
    for (frame.loop = 1; frame.loop < 4; frame.loop++) {
        frame.candidate = frame.loop + param_1;
        if (2 < frame.candidate) {
            frame.candidate = frame.candidate - 3;
        }
        frame.result = find_driver((int)player_team, frame.candidate);
        if (frame.result == 0) goto loop_end;
        if ((((char)drivers[frame.result - 1].absence_races == 0) &&
            (chassis[player_team][frame.candidate].season_built >= 0)) &&
            (chassis[player_team][frame.candidate].engine_fitted != 0)) {
            cars[DAT_0058a600 * 3 + frame.candidate].status = 1;
            cars[DAT_0058a600 * 3 + frame.candidate].state = 8;
            return frame.candidate;
        }
    loop_end:
        ;
    }
    return -1;
}
