// MATCH: exact
// Oracle function at virtual address 0x004ce1c0.

#include "driver.h"

int find_driver(unsigned int param_1, unsigned int param_2);

unsigned int FUN_004ce1c0(int param_1)
{
    int mm;
    int pp;
    int jj;
    int ww;

    if ((char)drivers[param_1].absence_races != 0) {
        return 0;
    }
    if (drivers[param_1].contract_races_left < 4) {
        return 0;
    }
    mm = drivers[param_1].team;
    if (mm >= 0xe) {
        return 0;
    }
    pp = find_driver(mm, 0);
    jj = find_driver(mm, 1);
    ww = find_driver(mm, 2);
    if ((((drivers[param_1].seat == 0) &&
        ((char)drivers[jj - 1].absence_races == 0)) && (ww != 0)) &&
        ((char)drivers[ww - 1].absence_races == 0)) {
        return 1;
    }
    if (((drivers[param_1].seat == 1) &&
        ((char)drivers[pp - 1].absence_races == 0)) &&
        ((ww != 0 && ((char)drivers[ww - 1].absence_races == 0)))) {
        return 1;
    }
    if (((drivers[param_1].seat == 2) &&
        ((char)drivers[pp - 1].absence_races == 0)) &&
        ((char)drivers[ww - 1].absence_races == 0)) {
        return 1;
    }
    return 0;
}
