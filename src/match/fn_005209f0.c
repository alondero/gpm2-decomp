// MATCH: exact
// Oracle function at virtual address 0x005209f0.

#include "car.h"

extern unsigned char DAT_006510d1;
extern unsigned char session_type;
extern char DAT_0066dea0[];
extern char DAT_0066dea4[];
extern char DAT_0066dea8[];
extern char DAT_0066e4e0[];
extern int DAT_0066e50c;
extern int FUN_0052e690();

void FUN_005209f0(int car, int other_car, int param_3)
{
#pragma pack(push, 1)
    struct {
        int driver;
        int team;
        int other_team;
        int local_c;
        int other_driver;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.other_team = -1;
    _f.local_c = param_3;
    if (other_car != -1) {
        _f.other_team = cars[other_car].team;
        _f.driver = cars[other_car].driver;
    }
    if (car != -1) {
        _f.team = cars[car].team;
        _f.other_driver = cars[car].driver;
    }
    if (session_type == 5) {
        switch (param_3) {
        case 2:
        case 4:
        case 5:
        case 6:
            FUN_0052e690(5, car, other_car);
            _f.local_4 = 0;
            break;
        case 0x14:
            _f.local_4 = 0;
            FUN_0052e690(0xb, -1, -1);
            break;
        default:
            if (cars[car].state == 0x82) {
                return;
            }
            else {
                switch (param_3) {
                case 7:
                    _f.local_4 = 1;
                    FUN_0052e690(4, car, other_car);
                    break;
                case 3:
                    _f.local_4 = 2;
                    break;
                case 8:
                    _f.local_4 = 1;
                    break;
                case 1:
                    FUN_0052e690(3, car, other_car);
                    _f.local_4 = 2;
                    break;
                case 0xa:
                    _f.local_4 = 2;
                    break;
                }
            }
        }
    }
    else {
        if (param_3 == 0x14) {
            _f.local_4 = 0;
            FUN_0052e690(0xb, -1, -1);
        }
        else {
            return;
        }
    }
    if (((other_car == -1 && (car == -1 || (1 << (char)_f.local_4 & *(unsigned char *)(DAT_0066e4e0 + car)) != 0)) || (other_car != -1 && (1 << (char)_f.local_4 & *(unsigned char *)(DAT_0066e4e0 + other_car)) != 0) || param_3 == 0x14) && DAT_006510d1 != 9 && (DAT_006510d1 == 0 || DAT_006510d1 == 1 || DAT_006510d1 == 0xa || param_3 == 0x14)) {
        if (_f.local_c == 1 || _f.local_c == 0xa) {
            if (cars[car].state == 0x86 || cars[car].state == 0x84 || cars[car].state == 0x85 || cars[car].state == 0x82) {
                return;
            }
        }
        else {
            if ((_f.local_c == 7 || _f.local_c == 8) && cars[car].pit_wish == 0x64) {
                return;
            }
        }
        *(int *)(DAT_0066dea0 + (DAT_0066e50c << 4)) = param_3;
        *(int *)(DAT_0066dea4 + (DAT_0066e50c << 4)) = car;
        *(int *)(DAT_0066dea8 + (DAT_0066e50c << 4)) = other_car;
        DAT_0066e50c++;
    }
}
