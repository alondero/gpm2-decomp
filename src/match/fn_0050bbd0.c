// MATCH: exact
// Oracle function at virtual address 0x0050bbd0.

#include "car.h"

extern short focus_car;
int FUN_004a1f20();

int FUN_0050bbd0(int mode, int start)
{
    int pp;
    int mm;
    int jj;
    int ww;

    jj = 0;
    ww = focus_car;
    focus_car = 0xffff;
    for (; jj < 3; jj++) {
        pp = jj + start;
        if (pp > 2) {
            pp -= 3;
        }
        mm = FUN_004a1f20(pp, mode);
        if (focus_car != mm && cars[mm].status < 8) {
            focus_car = ww;
            return pp;
        }
    }
    focus_car = ww;
    return start;
}
