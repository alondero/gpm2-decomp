// MATCH: exact
// Oracle function at virtual address 0x00527180.

#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_0069f61e[][3704];

int car_number(int car)
{
    int value;

    value = DAT_0069f61e[*(short *)(DAT_00638ba8 + car * 0x606 + 0x24)]
        [cars[car].seat];
    if (cars[car].seat == 3) {
        if (cars[car - 1].status >= 8) {
            value = teams[cars[car].team].car_number[1];
        } else if (cars[car - 2].status >= 8) {
            value = teams[cars[car].team].car_number[0];
        }
    }
    return value;
}
