// MATCH: exact
// Oracle function at virtual address 0x004e2960.

#include "chassis.h"
#include "track.h"

int FUN_004e2960(int team, int seat)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int gear_ratio;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.gear_ratio = chassis[team][seat].gear_ratio[chassis[team][seat].gears - 2];
    if (current_track.wing_angle < 0x20) {
        if (_f.gear_ratio < 0x65) {
            return 1;
        }
        if (_f.gear_ratio > 0x69) {
            return 2;
        }
    }
    else {
        if (current_track.wing_angle > 0x3c) {
            if (_f.gear_ratio < 0x5b) {
                return 1;
            }
            if (_f.gear_ratio > 0x5f) {
                return 2;
            }
        }
        else {
            if (_f.gear_ratio < 0x60) {
                return 1;
            }
            if (_f.gear_ratio > 0x64) {
                return 2;
            }
        }
    }
    _f.gear_ratio = chassis[team][seat].gear_ratio[0];
    if (_f.gear_ratio > 0x14) {
        return 3;
    }
    return 0;
}
