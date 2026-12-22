// MATCH: exact
// Oracle function at virtual address 0x0049b730.

#include "car.h"

extern short DAT_00645dd8;
extern short car_count;
extern int FUN_00403710();

char FUN_0049b730(int car, int param_2, int param_3)
{
    int the_car;
    int local_1;

    local_1 = 3;
    if (cars[car].state == 0x8c || cars[car].state == 0x80) {
        return 0;
    }
    switch (cars[car].heading) {
    case 2:
        param_2 -= local_1;
    case 0:
    case 1:
    case 0xf:
        param_3 += local_1;
        break;
    case 6:
        param_2 -= local_1;
    case 7:
    case 8:
    case 9:
        param_3 -= local_1;
        break;
    case 0xa:
        param_3 -= local_1;
    case 3:
    case 4:
    case 5:
        param_2 -= local_1;
        break;
    case 0xe:
        param_3 += local_1;
    case 0xb:
    case 0xc:
    case 0xd:
        param_2 += local_1;
        break;
    }
    if (param_2 < 0) {
        param_2 = 0;
    }
    if (param_3 < 0) {
        param_3 = 0;
    }
    if (param_2 > 0x27e) {
        param_2 = 0x27e;
    }
    if (param_3 > 0x1b7) {
        param_3 = 0x1b7;
    }
    for (the_car = 0; car_count > the_car; the_car++) {
        if (cars[the_car].status >= 8) {
            continue;
        }
        if (cars[the_car].state == 0xf) {
            continue;
        }
        if (cars[the_car].state == 0x87) {
            continue;
        }
        if (cars[the_car].state == 0x82) {
            continue;
        }
        if (cars[the_car].state == 0x8d) {
            continue;
        }
        if (cars[the_car].state == 0x85) {
            continue;
        }
        if (cars[the_car].state == 0x13) {
            continue;
        }
        if (cars[the_car].state == 0x8e) {
            continue;
        }
        if ((car + 0) == the_car) {
            continue;
        }
        if (cars[the_car].hidden != 0) {
            continue;
        }
        if (FUN_00403710(cars[the_car].x, cars[the_car].y, param_2, param_3, 5) == 1) {
            DAT_00645dd8 = the_car;
            return 1;
        }
    }
    return 0;
}
