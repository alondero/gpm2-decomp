// MATCH: exact
// Oracle function at virtual address 0x00520490.

#include "car.h"

extern unsigned int DAT_00638ba8;

void compare_lap_zones(unsigned int faster, int car)
{
    int this_aiStack_2c[5];
    int aiStack_18[5];
    int aiStack_68[5];
    int this_aiStack_7c[5];
    int aiStack_5[5];
    int aiStack_40[5];
    int local_1;
    int this_sample;

    for (this_sample = 0; this_sample < 5; this_sample = this_sample + 1) {
        this_aiStack_7c[this_sample] = 0;
        aiStack_68[this_sample] = 0;
        aiStack_5[this_sample] = 0;
        aiStack_40[this_sample] = 0;
        this_aiStack_2c[this_sample] = 0;
        aiStack_18[this_sample] = 0;
    }
    for (this_sample = 0; this_sample < 0x118; this_sample = this_sample + 1) {
        if ((0 < cars[car].best_speed[this_sample]) &&
            (0 < cars[car].lap_speed[this_sample])) {
            local_1 = cars[car].best_zone[this_sample];
            this_aiStack_7c[local_1] =
                this_aiStack_7c[local_1] + (int)*(unsigned char *)((char *)(car * 0x606 + DAT_00638ba8 + 0x19a) + this_sample);
            aiStack_5[local_1] = aiStack_5[local_1] + 1;
            local_1 = cars[car].lap_zone[this_sample];
            aiStack_68[local_1] =
                aiStack_68[local_1] + (int)*(unsigned char *)((char *)(car * 0x606 + DAT_00638ba8 + 0x82) + this_sample);
            aiStack_40[local_1] = aiStack_40[local_1] + 1;
        }
    }
    for (this_sample = 0; this_sample < 5; this_sample = this_sample + 1) {
        if (0 < aiStack_5[this_sample]) {
            this_aiStack_2c[this_sample] = this_aiStack_7c[this_sample] / aiStack_5[this_sample];
        }
        if (0 < aiStack_40[this_sample]) {
            aiStack_18[this_sample] = aiStack_68[this_sample] / aiStack_40[this_sample];
        }
    }
    for (this_sample = 0x109; this_sample < 0x10e; this_sample = this_sample + 1) {
        cars[car].lap_zone[this_sample] = aiStack_18[this_sample - 0x109];
        cars[car].best_zone[this_sample] = this_aiStack_2c[this_sample - 0x109];
    }
}
