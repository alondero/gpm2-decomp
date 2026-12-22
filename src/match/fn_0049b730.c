// MATCH: exact
// Oracle function at virtual address 0x0049b730.

#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern short car_ahead;
extern short car_count;
extern int points_are_close();

char find_car_in_front(int car, int other_x, int other_y)
{
    int the_car;
    int local_1;

    local_1 = 3;
    if (cars[car].state == 0x8c || cars[car].state == 0x80) {
        return 0;
    }
    switch (cars[car].heading) {
    case 2:
        other_x -= local_1;
    case 0:
    case 1:
    case 0xf:
        other_y += local_1;
        break;
    case 6:
        other_x -= local_1;
    case 7:
    case 8:
    case 9:
        other_y -= local_1;
        break;
    case 0xa:
        other_y -= local_1;
    case 3:
    case 4:
    case 5:
        other_x -= local_1;
        break;
    case 0xe:
        other_y += local_1;
    case 0xb:
    case 0xc:
    case 0xd:
        other_x += local_1;
        break;
    }
    if (other_x < 0) {
        other_x = 0;
    }
    if (other_y < 0) {
        other_y = 0;
    }
    if (other_x > 0x27e) {
        other_x = 0x27e;
    }
    if (other_y > 0x1b7) {
        other_y = 0x1b7;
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
        if (car == the_car) {
            continue;
        }
        if (cars[the_car].hidden != 0) {
            continue;
        }
        if (points_are_close(cars[the_car].x, cars[the_car].y, other_x, other_y, 5) == 1) {
            car_ahead = the_car;
            return 1;
        }
    }
    return 0;
}
