// MATCH: exact
// Oracle function at virtual address 0x004c9870.

#include "chassis.h"
#include "team.h"

extern unsigned short banned_driver_aids;

void fit_legal_driver_aids(int team, int seat)
{
    int i;

    chassis[team][seat].driver_aids = 0;
    for (i = 0; i < 9; i = i + 1) {
        if (((1 << i) & banned_driver_aids) == 0) {
            if (teams[team].line_progress[i] > 0) {
                chassis[team][seat].driver_aids =
                    chassis[team][seat].driver_aids |
                    (1 << i);
            }
        }
    }
}
