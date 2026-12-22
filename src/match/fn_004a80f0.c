// MATCH: exact
// Oracle function at virtual address 0x004a80f0.

#include "car.h"
#include "chassis.h"

extern char car_incident;
int part_can_fail(int team, int seat, int component);
int rand();

void apply_car_incidents(void)
{
    char *the_row;
    int this_random;
    int the_counter;
    int the_flag;

    for (the_counter = 0; the_counter < 0x27; the_counter = the_counter + 1) {
        if ((cars[the_counter].status == 5) ||
            (cars[the_counter].status == 0x19)) {
            the_flag = 1;
        }
        else {
            the_flag = 0;
        }
        if ((the_flag) && ((&car_incident)[the_counter] != 0)) {
            the_row = &chassis[cars[the_counter].team][0].part[(unsigned int)cars[the_counter].seat * 0x90 * 1];
            switch((&car_incident)[the_counter]) {
            case 4:
                do {
                    this_random = (rand() * 0x13) / 0x7fff;
                } while (part_can_fail((int)cars[the_counter].team,
                    cars[the_counter].seat, this_random) == 0);
                *(short *)(the_row + this_random * 2 + 0x2e) = 0;
                break;
            case 5:
                *(short *)(the_row + 0x34) = 0;
                break;
            case 7:
                *(short *)(the_row + 0x2e) = 0;
                break;
            case 8:
                *(short *)(the_row + 0x3c) = 0;
                break;
            case 9:
                *(short *)(the_row + 0x32) = 0;
                break;
            case 0xf:
                *(short *)(the_row + 0x36) = 0;
                break;
            }
        }
    }
}
