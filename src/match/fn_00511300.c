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

int FUN_00511300(int car)
{
#pragma pack(push, 1)
    struct {
        int team;
        int i;
        int result;
        int local_14;
        char local_10[4];
        int local_c;
        int driver;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.driver = cars[car].driver;
    _f.team = cars[car].team;
    _f.result = 0;
    if (_f.driver == -1) {
        return 0;
    }
    _f.result += (char)drivers[_f.driver].quickness * 2;
    _f.result += (char)drivers[_f.driver].experience;
    _f.result += (char)drivers[_f.driver].stamina - 2;
    _f.result += (char)drivers[_f.driver].intelligence / 2;
    _f.result += (char)drivers[_f.driver].reliability / 2;
    if (target_weather >= 2) {
        _f.result += (char)drivers[_f.driver].wet_weather * 2;
    }
    *(double *)_f.local_10 = (double)(9 - teams[_f.team].quality);
    *(double *)_f.local_10 = *(double *)_f.local_10 * *(double *)_f.local_10 * *(double *)_f.local_10;
    *(double *)_f.local_10 = sqrt(*(int *)_f.local_10, _f.local_c);
    _f.result += (int)*(double *)_f.local_10;
    if (chassis[_f.team][cars[car].seat].season_built < season_number) {
        _f.result -= 0x32;
    }
    if (teams[_f.team].control == 1) {
        for (_f.i = 0; _f.i < 0x13; _f.i++) {
            if (FUN_005115b0(_f.team, car, _f.i) != 0) {
                _f.local_14 = ((short (*)[216])(DAT_006b47ae + car * 0x90 + _f.i * 2))[_f.team][0];
                if ((_f.local_14 + 0) < _f.local_4) {
                    _f.local_4 = _f.local_14;
                }
            }
        }
        if (_f.local_4 < 5) {
            _f.result = 0;
        }
        else {
            if (_f.local_4 < 0x28) {
                _f.result -= 0x14;
            }
        }
    }
    if (_f.result > 0x37) {
        _f.result = 0x32;
    }
    return _f.result;
}
