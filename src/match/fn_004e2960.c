// MATCH: exact
// Oracle function at virtual address 0x004e2960.

#include "chassis.h"
#include "track.h"

int FUN_004e2960(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.local_4 = chassis[param_1][param_2].gear_ratio[chassis[param_1][param_2].gears - 2];
    if (current_track.wing_angle < 0x20) {
        if (_f.local_4 < 0x65) {
            return 1;
        }
        if (_f.local_4 > 0x69) {
            return 2;
        }
    }
    else {
        if (current_track.wing_angle > 0x3c) {
            if (_f.local_4 < 0x5b) {
                return 1;
            }
            if (_f.local_4 > 0x5f) {
                return 2;
            }
        }
        else {
            if (_f.local_4 < 0x60) {
                return 1;
            }
            if (_f.local_4 > 0x64) {
                return 2;
            }
        }
    }
    _f.local_4 = chassis[param_1][param_2].gear_ratio[0];
    if (_f.local_4 > 0x14) {
        return 3;
    }
    return 0;
}
