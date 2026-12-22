// MATCH: exact
// Oracle function at virtual address 0x00464eb0.

#include "chassis.h"

unsigned int FUN_00464eb0(int team, int seat)
{
    struct {
        short *cursor;
        int index;
    } f;

    f.index = 0;
    f.cursor = (short *)((int)(chassis[team][seat].part) + 0x2e);
    for (; f.index < 0x13; f.index = f.index + 1) {
        if (*f.cursor++ != 0) {
            return 0;
        }
    }
    return 1;
}
