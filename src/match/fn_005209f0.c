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
extern int report_incident();

void FUN_005209f0(int car, int other_car, int param_3)
{
    int local_8;
    int the_other_driver;
    int other_team;
    int other_team_5;
    int local_1;
    int this_driver;

    other_team_5 = -1;
    local_1 = param_3;
    if (other_car != -1) {
        other_team_5 = cars[other_car].team;
        this_driver = cars[other_car].driver;
    }
    if (car != -1) {
        other_team = cars[car].team;
        the_other_driver = cars[car].driver;
    }
    if (session_type == 5) {
        switch (param_3) {
        case 2:
        case 4:
        case 5:
        case 6:
            report_incident(5, car, other_car);
            local_8 = 0;
            break;
        case 0x14:
            local_8 = 0;
            report_incident(0xb, -1, -1);
            break;
        default:
            if (cars[car].state == 0x82) {
                return;
            }
            else {
                switch (param_3) {
                case 7:
                    local_8 = 1;
                    report_incident(4, car, other_car);
                    break;
                case 3:
                    local_8 = 2;
                    break;
                case 8:
                    local_8 = 1;
                    break;
                case 1:
                    report_incident(3, car, other_car);
                    local_8 = 2;
                    break;
                case 0xa:
                    local_8 = 2;
                    break;
                }
            }
        }
    }
    else {
        if (param_3 == 0x14) {
            local_8 = 0;
            report_incident(0xb, -1, -1);
        }
        else {
            return;
        }
    }
    if (((other_car == -1 && (car == -1 || (1 << (char)local_8 & *(unsigned char *)(DAT_0066e4e0 + car)) != 0)) || (other_car != -1 && (1 << (char)local_8 & *(unsigned char *)(DAT_0066e4e0 + other_car)) != 0) || param_3 == 0x14) && DAT_006510d1 != 9 && (DAT_006510d1 == 0 || DAT_006510d1 == 1 || DAT_006510d1 == 0xa || param_3 == 0x14)) {
        if (local_1 == 1 || local_1 == 0xa) {
            if (cars[car].state == 0x86 || cars[car].state == 0x84 || cars[car].state == 0x85 || cars[car].state == 0x82) {
                return;
            }
        }
        else {
            if ((local_1 == 7 || local_1 == 8) && cars[car].pit_wish == 0x64) {
                return;
            }
        }
        *(int *)(DAT_0066dea0 + (DAT_0066e50c << 4)) = param_3;
        *(int *)(DAT_0066dea4 + (DAT_0066e50c << 4)) = car;
        *(int *)(DAT_0066dea8 + (DAT_0066e50c << 4)) = other_car;
        DAT_0066e50c++;
    }
}
