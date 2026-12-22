// MATCH: exact
// Oracle function at virtual address 0x00511300.

#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern char target_weather;
extern unsigned char season_number;
extern char DAT_006b47ae[];
extern int FUN_005115b0();
extern double sqrt();

int FUN_00511300(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        char local_10[4];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = cars[param_1].driver;
    _f.local_20 = cars[param_1].team;
    _f.local_18 = 0;
    if (_f.local_8 == -1) {
        return 0;
    }
    _f.local_18 += (char)drivers[_f.local_8].quickness * 2;
    _f.local_18 += (char)drivers[_f.local_8].experience;
    _f.local_18 += (char)drivers[_f.local_8].stamina - 2;
    _f.local_18 += (char)drivers[_f.local_8].intelligence / 2;
    _f.local_18 += (char)drivers[_f.local_8].reliability / 2;
    if (target_weather >= 2) {
        _f.local_18 += (char)drivers[_f.local_8].wet_weather * 2;
    }
    *(double *)_f.local_10 = (double)(9 - teams[_f.local_20].quality);
    *(double *)_f.local_10 = *(double *)_f.local_10 * *(double *)_f.local_10 * *(double *)_f.local_10;
    *(double *)_f.local_10 = sqrt(*(int *)_f.local_10, _f.local_c);
    _f.local_18 += (int)*(double *)_f.local_10;
    if (chassis[_f.local_20][cars[param_1].seat].season_built < season_number) {
        _f.local_18 -= 0x32;
    }
    if (teams[_f.local_20].control == 1) {
        for (_f.local_1c = 0; _f.local_1c < 0x13; _f.local_1c++) {
            if (FUN_005115b0(_f.local_20, param_1, _f.local_1c) != 0) {
                _f.local_14 = ((short (*)[216])(DAT_006b47ae + param_1 * 0x90 + _f.local_1c * 2))[_f.local_20][0];
                if ((_f.local_14 + 0) < _f.local_4) {
                    _f.local_4 = _f.local_14;
                }
            }
        }
        if (_f.local_4 < 5) {
            _f.local_18 = 0;
        }
        else {
            if (_f.local_4 < 0x28) {
                _f.local_18 -= 0x14;
            }
        }
    }
    if (_f.local_18 > 0x37) {
        _f.local_18 = 0x32;
    }
    return _f.local_18;
}
