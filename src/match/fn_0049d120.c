// MATCH: exact
// Oracle function at virtual address 0x0049d120.

#include "chassis.h"
#include "team.h"

extern unsigned char DAT_006b4780;
int aid_wears_out(int line);

unsigned int driver_aids_are_outdated(int team, int seat)
{
    int i;
    unsigned char *p;

    p = &DAT_006b4780 + team * 0x1b0 + seat * 0x90;
    for (i = 0; i < 9; i = i + 1) {
        if (((aid_wears_out(i) == 1) &&
            (((unsigned int)*(unsigned short *)(p + 0x14) & (1 << i)) != 0)) &&
            (teams[team].line_progress[i] / 10 > (unsigned char)p[6] + 1)) {
            return 1;
        }
    }
    return 0;
}
