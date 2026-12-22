// MATCH: exact
// Oracle function at virtual address 0x004523e0.

#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069defe;
extern unsigned char DAT_0069df04;
int FUN_0042ae40(int param_1, int param_2);
unsigned int FUN_0042ae80(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00452350(unsigned int param_1);

unsigned int FUN_004523e0(int param_1, unsigned int param_2)
{
    struct {
        int flag;
        int category;
        int loop;
        int temp;
    } frame;

    frame.category = FUN_00452350(param_2);
    if (frame.category > 4) {
        return 1;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
        (4 < teams[param_1].last_position)) {
        return 2;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
        (*(int *)(&DAT_0069def6 + param_2 * 0x20) == 0) &&
        (teams[param_1].last_position < 8)) {
        frame.flag = 0;
        if ((int)teams[param_1].home_circuit ==
            *(short *)(&DAT_0069defe + param_2 * 0x20)) {
            frame.flag = 1;
        }
        else {
            for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
                frame.temp = FUN_004417d0(param_1, frame.loop) - 1;
                if ((frame.temp >= 0) &&
                    ((int)drivers[frame.temp].country ==
                    *(short *)(&DAT_0069defe + param_2 * 0x20))) {
                    frame.flag = 1;
                }
                if (FUN_0042ae40(param_1, frame.loop) != 0) {
                    frame.temp = FUN_0042ae80(param_1, frame.loop);
                    if ((int)drivers[frame.temp].country ==
                        *(short *)(&DAT_0069defe + param_2 * 0x20)) {
                        frame.flag = 1;
                    }
                }
            }
        }
        if (frame.flag == 0) {
            return 3;
        }
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
        (3 < teams[param_1].field_007) &&
        (teams[param_1].field_007 != 0xff)) {
        return 4;
    }
    if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1) &&
        (*(int *)(&DAT_0069def6 + param_2 * 0x20) == 0)) {
        if (((int)teams[param_1].home_circuit == *(short *)(&DAT_0069defe + param_2 * 0x20)) ||
            ((int)drivers[FUN_004417d0(param_1, 0) - 1].country == *(short *)(&DAT_0069defe + param_2 * 0x20)) ||
            ((int)drivers[FUN_004417d0(param_1, 1) - 1].country == *(short *)(&DAT_0069defe + param_2 * 0x20))) {
            goto postguard;
        }
        if (FUN_004417d0(param_1, 2) != 0) {
            if ((int)drivers[FUN_004417d0(param_1, 2) - 1].country == (int)teams[param_1].home_circuit) {
                goto postguard;
            }
        }
        return 5;
    }
postguard:;
    if ((frame.category >= 2) &&
        (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1)) {
        return 6;
    }
    if ((teams[param_1].engine != param_2) &&
        (frame.category >= 1) &&
        (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 0)) {
        return 7;
    }
    if ((unsigned int)(*(int *)(&DAT_0069def6 + param_2 * 0x20) * 3) >=
        teams[param_1].cash) {
        return 8;
    }
    if (teams[param_1].engine != param_2) {
        if (teams[param_1].previous_engine == param_2) {
            return 9;
        }
        if ((*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) &&
            (teams[param_1].older_engine == param_2)) {
            return 10;
        }
    }
    if (3 < teams[param_1].field_772) {
        return 0xb;
    }
    if (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 2) {
        return -1;
    }
    if (*(short *)(&DAT_0069df04 + param_2 * 0x20) == 1) {
        return -2;
    }
    else {
        return -3;
    }
}
