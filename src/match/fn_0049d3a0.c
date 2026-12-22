// MATCH: exact
// Oracle function at virtual address 0x0049d3a0.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern char weather_now;
extern unsigned char session_type;
extern int FUN_00487130();
extern int FUN_005126f0();
extern int car_number();
extern int rand();

int FUN_0049d3a0(int param_1, int car)
{
#pragma pack(push, 1)
    struct {
        int result;
        int tyre_pressure;
    } _f;
#pragma pack(pop)

    switch (param_1) {
    case 6:
        _f.result = 1;
        if (weather_now == 0) {
            _f.result = 0x14;
        }
        else {
            if (weather_now == 1) {
                _f.result = 3;
            }
        }
        if (car != -1) {
            if (teams[cars[car].team].control != 1) {
                if (weather_now <= 1 && cars[car].lap >= 5) {
                    cars[car].pit_request = 1;
                }
            }
            else {
                if (FUN_00487130() != 6) {
                    FUN_005126f0(car, car_number(car), 0x65, 0);
                }
            }
        }
        break;
    case 8:
        _f.result = 5;
        break;
    case 9:
        if (session_type == 2) {
            _f.result = 6;
        }
        else {
            _f.result = 3;
        }
        break;
    case 0xa:
        _f.result = 2;
        break;
    case 0xb:
        _f.result = 1;
        break;
    case 7:
        _f.result = 0xa;
        break;
    }
    if (car != -1) {
        _f.tyre_pressure = chassis[cars[car].team][cars[car].seat].tyre_pressure;
        if (_f.tyre_pressure < -0x5a) {
            _f.tyre_pressure = 0xb4;
        }
        if (_f.tyre_pressure < 0) {
            _f.tyre_pressure = 0;
        }
        if (_f.tyre_pressure < 0x5a) {
            if (rand() * 3 / 0x7fff == 0) {
                _f.result--;
            }
        }
        else {
            if (_f.tyre_pressure > 0x5a && rand() * 3 / 0x7fff == 0) {
                _f.result++;
            }
        }
    }
    return _f.result;
}
