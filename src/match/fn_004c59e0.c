// MATCH: exact
// Oracle function at virtual address 0x004c59e0.

#include "result.h"
#include "car.h"

extern unsigned char roll_length;
extern char car_incident[];
extern short finisher_count;

void FUN_004c59e0(int team)
{
#pragma pack(push, 1)
    struct {
        int car;
        int other_car;
        char local_1c[28];
    } _f;
#pragma pack(pop)

    _f.other_car = 0;
    _f.car = 0;
    if (roll_length > 0x1a) {
        roll_length = 0x1a;
    }
    for (; _f.other_car < 0x27; _f.other_car++) {
        if (cars[_f.other_car].team == team) {
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                if ((cars[_f.car].position + 0) > cars[_f.other_car].position && cars[_f.car].status < 8) {
                    (cars[_f.car].position)--;
                }
            }
            for (_f.car = 0; finisher_count - 1 > _f.car; _f.car++) {
                if (race_finishers[_f.car].car == _f.other_car) {
                    *(struct finisher *)_f.local_1c = race_finishers[_f.car];
                    race_finishers[_f.car] = race_finishers[_f.car + 1];
                    race_finishers[_f.car + 1] = *(struct finisher *)_f.local_1c;
                }
            }
            cars[_f.other_car].position = roll_length - 1;
            cars[_f.other_car].state = 0x82;
            *(char *)(car_incident + _f.other_car) = 0x46;
        }
    }
}
