// MATCH: exact
// Oracle function at virtual address 0x004a1f20.

#include "car.h"

extern short DAT_00645d00;

int FUN_004a1f20(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_00645d00;
    _f.local_8 = 0;
    _f.local_8 = param_2 * 3 + param_1;
    if (cars[_f.local_8].state == 0x8e || cars[_f.local_8].status >= 8) {
        return DAT_00645d00;
    }
    else {
        return _f.local_8;
    }
    for (; _f.local_8 < 0x27; _f.local_8++) {
        if (cars[_f.local_8].team == param_2 && cars[_f.local_8].seat == param_1 && cars[_f.local_8].state != 0x8e) {
            return _f.local_8;
        }
    }
    return _f.local_4;
}
