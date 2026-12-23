// MATCH: exact
// Oracle function at virtual address 0x0046d0f0.

#include "chassis.h"

int unpack_car_setup(int buffer)
{
    int the_team;
    struct chassis *car_chassis;

    the_team = *(int *)(buffer);
    buffer += 4;
    car_chassis = &chassis[the_team][(&*(int *)(buffer))[0]];
    buffer += 4;
    the_team = *(int *)(buffer);
    buffer += 4;
    car_chassis->gears = *(int *)(buffer);
    buffer += 4;
    for (the_team = 0; the_team < 7; the_team++) {
        car_chassis->gear_ratio[the_team] = *(int *)(buffer);
        buffer += 4;
    }
    car_chassis->tyre_pressure = *(int *)(buffer);
    buffer += 4;
    car_chassis->front_wing = *(int *)(buffer);
    buffer += 4;
    car_chassis->rear_wing = *(int *)(buffer);
    buffer += 4;
    car_chassis->tyre_pressure = *(int *)(buffer);
    buffer += 4;
    car_chassis->centre_of_gravity = *(int *)(buffer);
    buffer += 4;
    car_chassis->ballast = *(int *)(buffer);
    buffer += 4;
    car_chassis->weight = *(int *)(buffer);
    buffer += 4;
    car_chassis->brake_balance = *(int *)(buffer);
    buffer += 4;
    car_chassis->suspension[0] = *(char *)(buffer);
    buffer += 4;
    car_chassis->suspension[1] = *(char *)(buffer);
    buffer += 4;
    car_chassis->suspension[2] = *(char *)(buffer);
    buffer += 4;
    car_chassis->suspension[3] = *(char *)(buffer);
    buffer += 4;
    return buffer;
}
