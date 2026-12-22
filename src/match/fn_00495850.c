// MATCH: exact
// Oracle function at virtual address 0x00495850.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
extern char DAT_006b4794[];
extern int team_car();

int straight_aids_bonus(int team, int param_2)
{
    int car;
    int i;
    int result;
    int local_4_l;

    local_4_l = *(unsigned short *)(DAT_006b4794 + team * 0x1b0 + param_2 * 0x90);
    i = 0;
    result = 0;
    for (; i < 9; i++) {
        if ((local_4_l & 1 << (char)i) != 0) {
            switch (i) {
            case 2:
                result += teams[team].line_progress[i] / 0xa + 4;
                break;
            case 5:
                if ((local_4_l & 0x40) == 0) {
                    result += teams[team].line_progress[i] / 0xa;
                }
                break;
            case 6:
                result += teams[team].line_progress[i] / 0xa + 2;
                break;
            case 1:
                car = team_car(car, team);
                if (session_type == 5 && cars[car].laps_since_pit == 1) {
                    result += teams[team].line_progress[i] / 0xa;
                }
                break;
            }
        }
    }
    return result;
}
