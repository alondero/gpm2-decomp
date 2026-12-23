// MATCH: exact
// Oracle function at virtual address 0x0049d290.

#include "engine.h"
#include "chassis.h"
#include "team.h"

int cooling_is_good_enough(int team, int seat)
{
    int part;
    int cooling;

    part = (int)(chassis[team][seat].part);
    cooling = 0;
    cooling += *(unsigned char *)(part + 1) * 0xe;
    cooling += *(unsigned char *)(part + 0x11) * 0xa;
    cooling += *(unsigned char *)(part + 0xc) * 0x19;
    cooling += *(unsigned char *)(part + 0xb) * 0x12;
    if (engines[teams[team].engine].horsepower - 0x258 > cooling) {
        return 0;
    }
    else {
        return 1;
    }
}
