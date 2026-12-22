// MATCH: exact
// Oracle function at virtual address 0x004d1de0.

#include "chassis.h"
#include "team.h"

extern unsigned char DAT_006adb1e;
extern short DAT_00716120;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_004d1de0(unsigned int param_1, int param_2)
{
    struct {
        int loop[1];
        unsigned int packet[21];
        unsigned int *out;
    } frame;

    frame.out = frame.packet;
    *frame.out = param_2;
    frame.out = frame.out + 1;
    *frame.out = (int)DAT_00716120;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)DAT_006adb1e;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[param_2].engine;
    frame.out = frame.out + 1;
    *frame.out = teams[param_2].cash;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[param_2].chassis_percent;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[param_2].chassis_work_needed;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[param_2].chassis_work;
    frame.out = frame.out + 1;
    *frame.out = (unsigned int)teams[param_2].chassis_year;
    frame.out = frame.out + 1;
    for (frame.loop[0] = 0; frame.loop[0] < 3; frame.loop[0] = frame.loop[0] + 1) {
        *frame.out = (unsigned int)(unsigned char)((unsigned char (*)[0x90])(&chassis[param_2][0].field_88))[frame.loop[0]][0];
        frame.out = frame.out + 1;
        *frame.out = (int)*(short *)&((unsigned char (*)[0x90])(&chassis[param_2][0].season_built))[frame.loop[0]][0];
        frame.out = frame.out + 1;
    }
    FUN_00506c40(0x56, 0, param_1, 0, frame.packet, 0x54);
}
