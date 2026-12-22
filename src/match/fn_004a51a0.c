// MATCH: exact
// Oracle function at virtual address 0x004a51a0.

#include "transport.h"
#include "car.h"

extern unsigned int network_mode;
extern unsigned short coverage_follows_focus;
extern unsigned char coverage_flags;
int count_assistants(unsigned int team, int role);
int find_driver(unsigned int team, unsigned int seat);

void plan_transport(void)
{
    int other_car;
    int the_row;

    for (the_row = 0; the_row < 0xd; the_row = the_row + 1) {
        transport_plans[the_row].wanted[0] = count_assistants(the_row, 4) + 1;
        transport_plans[the_row].wanted[1] = count_assistants(the_row, 5) + 1;
        transport_plans[the_row].wanted[2] = count_assistants(the_row, 6) + 1;
        if (find_driver(the_row, 2) != 0) {
            transport_plans[the_row].wanted[3] = 3;
        }
        else {
            transport_plans[the_row].wanted[3] = 2;
        }
        transport_plans[the_row].wanted[4] = 3;
        transport_plans[the_row].wanted[5] = 100;
        transport_plans[the_row].hospitality = 4;
    }
    if (network_mode != 0) {
        coverage_follows_focus = 0;
        for (other_car = 0; other_car < 0x27; other_car = other_car + 1) {
            cars[other_car].flags =
                cars[other_car].flags | 0x200;
        }
    }
    else {
        coverage_follows_focus = 1;
    }
    for (the_row = 0; the_row < 0x27; the_row = the_row + 1) {
        (&coverage_flags)[the_row] = 0xff;
    }
}
