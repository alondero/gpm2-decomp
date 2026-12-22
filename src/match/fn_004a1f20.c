// MATCH: exact
// Oracle function at virtual address 0x004a1f20.

#include "car.h"

extern short focus_car;

int team_car(int seat, int team)
{
#pragma pack(push, 1)
    struct {
        int car;
        int other_car;
    } _f;
#pragma pack(pop)

    _f.other_car = focus_car;
    _f.car = 0;
    _f.car = team * 3 + seat;
    if (cars[_f.car].state == 0x8e || cars[_f.car].status >= 8) {
        return focus_car;
    }
    else {
        return _f.car;
    }
    for (; _f.car < 0x27; _f.car++) {
        if (cars[_f.car].team == team && cars[_f.car].seat == seat && cars[_f.car].state != 0x8e) {
            return _f.car;
        }
    }
    return _f.other_car;
}
