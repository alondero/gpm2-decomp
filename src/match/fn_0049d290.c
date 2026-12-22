// MATCH: exact
// Oracle function at virtual address 0x0049d290.

#include "engine.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_0;
extern int unused_1;
extern int unused_2;

int cooling_is_good_enough(int team, int seat)
{
    int the_part;
    int local_8;

    the_part = (int)(chassis[team][seat].part);
    local_8 = 0;
    local_8 += *(unsigned char *)(the_part + 1) * 0xe;
    local_8 += *(unsigned char *)(the_part + 0x11) * 0xa;
    local_8 += *(unsigned char *)(the_part + 0xc) * 0x19;
    local_8 += *(unsigned char *)(the_part + 0xb) * 0x12;
    if (engines[teams[team].engine].horsepower - 0x258 > local_8) {
        return 0;
    }
    else {
        return 1;
    }
}
