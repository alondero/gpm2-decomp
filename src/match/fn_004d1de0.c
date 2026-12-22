// MATCH: exact
// Oracle function at virtual address 0x004d1de0.

#include "chassis.h"
#include "team.h"

extern unsigned char season_number;
extern short current_year;
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);

void FUN_004d1de0(unsigned int target, int team)
{
    struct {
        int loop[1];
        unsigned int packet[21];
        unsigned int *out;
    } frame;

    frame.out = frame.packet;
    *frame.out = team;
    frame.out = frame.out + 1;
    *frame.out = (int)current_year;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)season_number;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[team].engine;
    frame.out = frame.out + 1;
    *frame.out = teams[team].cash;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[team].chassis_percent;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[team].chassis_work_needed;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[team].chassis_work;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[team].chassis_year;
    frame.out = frame.out + 1;
    for (frame.loop[0] = 0; frame.loop[0] < 3; frame.loop[0] = frame.loop[0] + 1) {
        *frame.out = (unsigned int)(unsigned char)((unsigned char (*)[0x90])(&chassis[team][0].engine_fitted))[frame.loop[0]][0];
        frame.out = frame.out + 1;
        *frame.out = (int)*(short *)&((unsigned char (*)[0x90])(&chassis[team][0].season_built))[frame.loop[0]][0];
        frame.out = frame.out + 1;
    }
    send_packet(0x56, 0, target, 0, frame.packet, 0x54);
}
