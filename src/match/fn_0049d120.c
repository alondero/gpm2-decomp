// MATCH: exact
// Oracle function at virtual address 0x0049d120.

#include "chassis.h"
#include "team.h"

int aid_wears_out(int line);

unsigned int driver_aids_are_outdated(int team, int seat)
{
    int i;
    unsigned char *p;

    p = chassis[team][seat].part;
    for (i = 0; i < 9; i = i + 1) {
        if (((aid_wears_out(i) == 1) &&
            (((unsigned int)*(unsigned short *)(p + 0x14) & (1 << i)) != 0)) &&
            (teams[team].line_progress[i] / 10 > (unsigned char)p[6] + 1)) {
            return 1;
        }
    }
    return 0;
}
