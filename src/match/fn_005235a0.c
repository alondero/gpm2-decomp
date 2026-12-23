// MATCH: exact
// Oracle function at virtual address 0x005235a0.

#include "car.h"
#include "chassis.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned short race_flags;

void copy_performance_to_cars(void)
{
    int this_gear_ratios[7];
    int part_index;
    int other_car;
    int this_gear;
    int the_other_gear;
    int speed_above;

    other_car = 0;
    if ((network_mode != 0) && (network_player != 0) && ((race_flags & 8) == 0)) {
        goto function_end;
    }
    {
        for (; other_car < 0x27; other_car = other_car + 1) {
            part_index = (int)chassis[cars[other_car].team][(unsigned int)cars[other_car].seat].part;
            cars[other_car].brake_slowdown =
                *(unsigned short *)(part_index + 0x7c);
            cars[other_car].base_brake_slowdown =
                *(unsigned short *)(part_index + 0x7c);
            cars[other_car].acceleration =
                *(unsigned short *)(part_index + 0x80);
            cars[other_car].top_gear = *(unsigned char *)(part_index + 0x2a) - 1;
            this_gear = (unsigned int)cars[other_car].top_gear;
            if (6 < this_gear) {
                this_gear = 4;
            }
            cars[other_car].speed = 0;
            cars[other_car].gear = 0;
            cars[other_car].revs = 0;
            this_gear_ratios[0] = 0;
            for (the_other_gear = 1; the_other_gear <= (int)this_gear; the_other_gear = the_other_gear + 1) {
                this_gear_ratios[the_other_gear] = (int)*(short *)(part_index + the_other_gear * 2 + 0x1c);
            }
            speed_above = *(short *)(part_index + 0x82) - 7000;
            for (the_other_gear = 1; the_other_gear <= (int)this_gear; the_other_gear = the_other_gear + 1) {
                cars[other_car].gear_speeds[the_other_gear].fastest =
                    (this_gear_ratios[the_other_gear] * speed_above) / this_gear_ratios[this_gear] + 7000;
                if (cars[other_car].gear_speeds[the_other_gear].fastest < 2000) {
                    cars[other_car].gear_speeds[the_other_gear].slowest = 100;
                }
                else {
                    cars[other_car].gear_speeds[the_other_gear].slowest =
                        cars[other_car].gear_speeds[the_other_gear].fastest - 2000;
                }
            }
            cars[other_car].gear_speeds[this_gear].fastest =
                (int)*(short *)(part_index + 0x82);
            cars[other_car].gear_speeds[0].fastest = 7000;
            cars[other_car].gear_speeds[0].slowest = 0;
        }
    }
function_end:
    ;
}
