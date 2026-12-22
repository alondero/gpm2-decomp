// MATCH: exact
// Oracle function at virtual address 0x0052fd50.

#include "driver.h"
#include "team.h"

extern short player_team;
extern int rand();

int pit_stop_time(int driver, int change_tyres, int fuel_to_add)
{
#pragma pack(push, 1)
    struct {
        char local_18[2];
        short roll;
        int local_14;
        int roll_2;
        int roll_3;
        int local_8;
        int roll_4;
    } _f;
#pragma pack(pop)

    _f.roll_2 = 0;
    _f.roll_4 = 0;
    _f.roll_3 = 0;
    if (change_tyres != 0) {
        _f.roll_2 = rand() * 0x3e8 / 0x7fff + 0xfa0;
    }
    if (fuel_to_add != 0) {
        _f.roll_4 = rand() * 0x3e8 / 0x7fff + 0x7d0;
        _f.roll_4 += fuel_to_add * 0x190;
    }
    _f.local_14 = _f.roll_4 > _f.roll_2 ? _f.roll_4 : _f.roll_2;
    if (teams[drivers[driver].team].control == 1 && teams[player_team].training_result[3] != 0 && _f.local_14 > 0x258) {
        _f.local_14 -= 0x1f4;
    }
    _f.local_8 = (char)drivers[driver].experience + 0x3f;
    if (rand() * _f.local_8 / 0x7fff == 0) {
        _f.roll_3 = rand() * 3 / 0x7fff + 1;
        switch (_f.roll_3) {
        case 1:
            if (change_tyres != 0) {
                _f.local_14 += rand() * 0xbb8 / 0x7fff + 0xbb8;
            }
            else {
                _f.roll_3 = 0;
            }
            break;
        case 2:
            if (fuel_to_add != 0) {
                _f.local_14 += rand() * 0x2328 / 0x7fff + 0xbb8;
            }
            else {
                _f.roll_3 = 0;
            }
            break;
        default:
            _f.local_14 += rand() * 0x7d0 / 0x7fff + 0x7d0;
            break;
        }
    }
    if (_f.local_14 < 0x7d0) {
        _f.local_14 += rand() * 0x1f4 / 0x7fff + 0x7d0;
    }
    *(short *)_f.local_18 = _f.local_14;
    _f.roll = _f.roll_3;
    return *(int *)_f.local_18;
}
