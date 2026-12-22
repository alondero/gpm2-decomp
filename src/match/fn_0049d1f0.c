// MATCH: exact
// Oracle function at virtual address 0x0049d1f0.

#include "chassis.h"

int FUN_0049d1f0(int team, int seat, int horsepower)
{
    struct {
        char *row;
        int threshold;
    } f;

    f.row = chassis[team][seat].part;
    f.threshold = (unsigned int)(unsigned char)f.row[2] * 0x19 + 0x294;
    if (*(short *)(f.row + 0x2a) == 6) {
        f.threshold = f.threshold + 10;
    }
    else if (*(short *)(f.row + 0x2a) == 5) {
        f.threshold = f.threshold + 0x14;
    }
    if (f.threshold < horsepower) {
        return 0;
        goto function_end;
    }
    return 1;
function_end:
    ;
}
