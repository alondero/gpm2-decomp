// MATCH: exact
// Oracle function at virtual address 0x0051f8a0.

#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned char session_type;
extern int DAT_00638ba8;
extern unsigned char DAT_006b479a[];
extern unsigned char DAT_006b47ac[];

#define CARW(off) *(short *)&((char *)&cars[0])[car * 0x606 + (off)]
#define CARB(off) ((unsigned char *)DAT_00638ba8)[car * 0x606 + (off)]
#define MIXED(base) *(short *)&base[CARB(0x26) * 0x90 + CARW(0x24) * 0x1b0]

char setup_is_extreme(int car)
{
    int value;

    if (session_type == 4) {
        return 0;
    }
    if (MIXED(DAT_006b47ac) > 0x50) {
        return 1;
    }
    if (MIXED(DAT_006b47ac) < 0x1e) {
        return 1;
    }
    value = MIXED(DAT_006b479a);
    if (value < -0x5a) {
        value = 0xb4;
    }
    if (value < 0) {
        value = 0;
    }
    if (value < 0xa) {
        return 1;
    }
    if (value > 0xaa) {
        return 1;
    }
}
