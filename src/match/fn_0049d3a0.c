// MATCH: exact
// Oracle function at virtual address 0x0049d3a0.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern char DAT_00645fca;
extern unsigned char DAT_0066dc37;
extern int FUN_00487130();
extern int FUN_005126f0();
extern int FUN_00527180();
extern int rand();

int FUN_0049d3a0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_1) {
    case 6:
        _f.local_8 = 1;
        if (DAT_00645fca == 0) {
            _f.local_8 = 0x14;
        }
        else {
            if (DAT_00645fca == 1) {
                _f.local_8 = 3;
            }
        }
        if (param_2 != -1) {
            if (teams[cars[param_2].team].control != 1) {
                if (DAT_00645fca <= 1 && cars[param_2].lap >= 5) {
                    cars[param_2].field_078 = 1;
                }
            }
            else {
                if (FUN_00487130() != 6) {
                    FUN_005126f0(param_2, FUN_00527180(param_2), 0x65, 0);
                }
            }
        }
        break;
    case 8:
        _f.local_8 = 5;
        break;
    case 9:
        if (DAT_0066dc37 == 2) {
            _f.local_8 = 6;
        }
        else {
            _f.local_8 = 3;
        }
        break;
    case 0xa:
        _f.local_8 = 2;
        break;
    case 0xb:
        _f.local_8 = 1;
        break;
    case 7:
        _f.local_8 = 0xa;
        break;
    }
    if (param_2 != -1) {
        _f.local_4 = chassis[cars[param_2].team][cars[param_2].seat].tyre_pressure;
        if (_f.local_4 < -0x5a) {
            _f.local_4 = 0xb4;
        }
        if (_f.local_4 < 0) {
            _f.local_4 = 0;
        }
        if (_f.local_4 < 0x5a) {
            if (rand() * 3 / 0x7fff == 0) {
                _f.local_8--;
            }
        }
        else {
            if (_f.local_4 > 0x5a && rand() * 3 / 0x7fff == 0) {
                _f.local_8++;
            }
        }
    }
    return _f.local_8;
}
