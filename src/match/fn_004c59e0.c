// MATCH: exact
// Oracle function at virtual address 0x004c59e0.

#include "result.h"
#include "car.h"

extern int unused_0;
extern unsigned char roll_length;
extern char car_incident[];
extern short finisher_count;

void disqualify_team(int team)
{
    char local_1c[28];
    int this_car;
    int this_other_car;

    this_other_car = 0;
    this_car = 0;
    if (roll_length > 0x1a) {
        roll_length = 0x1a;
    }
    for (; this_other_car < 0x27; this_other_car++) {
        if (cars[this_other_car].team == team) {
            for (this_car = 0; this_car < 0x27; this_car++) {
                if (cars[this_car].position > cars[this_other_car].position && cars[this_car].status < 8) {
                    cars[this_car].position--;
                }
            }
            for (this_car = 0; finisher_count - 1 > this_car; this_car++) {
                if (race_finishers[this_car].car == this_other_car) {
                    *(struct finisher *)local_1c = race_finishers[this_car];
                    race_finishers[this_car] = race_finishers[this_car + 1];
                    race_finishers[this_car + 1] = *(struct finisher *)local_1c;
                }
            }
            cars[this_other_car].position = roll_length - 1;
            cars[this_other_car].state = 0x82;
            *(char *)(car_incident + this_other_car) = 0x46;
        }
    }
}
