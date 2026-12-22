// MATCH: exact
// Oracle function at virtual address 0x00527180.

#include "car.h"
#include "team.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_0069f61e[][3704];

int car_number(int car)
{
    int value;

    value = DAT_0069f61e[*(short *)(DAT_00638ba8 + car * 0x606 + 0x24)]
        [DAT_00638ba8[car * 0x606 + 0x26]];
    if (DAT_00638ba8[car * 0x606 + 0x26] == 3) {
        if (DAT_00638ba8[(car - 1) * 0x606 + 0x514] >= 8) {
            value = ((unsigned char *)DAT_0069f61e)[cars[car].team * 3704 + 1];
        } else if (DAT_00638ba8[(car - 2) * 0x606 + 0x514] >= 8) {
            value = ((unsigned char *)DAT_0069f61e)[cars[car].team * 3704];
        }
    }
    return value;
}
