// MATCH: exact
// Oracle function at virtual address 0x004c9870.

#include "chassis.h"
#include "team.h"

extern unsigned short banned_driver_aids;

void FUN_004c9870(int param_1, int param_2)
{
    int local_8;

    chassis[param_1][param_2].driver_aids = 0;
    for (local_8 = 0; local_8 < 9; local_8 = local_8 + 1) {
        if (((1 << local_8) & banned_driver_aids) == 0) {
            if (teams[param_1].line_progress[local_8] > 0) {
                chassis[param_1][param_2].driver_aids =
                    chassis[param_1][param_2].driver_aids |
                    (1 << local_8);
            }
        }
    }
}
