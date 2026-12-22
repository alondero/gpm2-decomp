// MATCH: exact
// Oracle function at virtual address 0x00495850.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
extern char DAT_006b4794[];
extern int FUN_004a1f20();

int FUN_00495850(int param_1, int param_2)
{
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_4_l = *(unsigned short *)(DAT_006b4794 + param_1 * 0x1b0 + param_2 * 0x90);
    local_c_g = 0;
    local_8 = 0;
    for (; local_c_g < 9; local_c_g++) {
        if ((local_4_l & 1 << (char)local_c_g) != 0) {
            switch (local_c_g) {
            case 2:
                local_8 += teams[param_1].line_progress[local_c_g] / 0xa + 4;
                break;
            case 5:
                if ((local_4_l & 0x40) == 0) {
                    local_8 += teams[param_1].line_progress[local_c_g] / 0xa;
                }
                break;
            case 6:
                local_8 += teams[param_1].line_progress[local_c_g] / 0xa + 2;
                break;
            case 1:
                local_10_f = FUN_004a1f20(local_10_f, param_1);
                if (session_type == 5 && cars[local_10_f].laps_since_pit == 1) {
                    local_8 += teams[param_1].line_progress[local_c_g] / 0xa;
                }
                break;
            }
        }
    }
    return local_8;
}
