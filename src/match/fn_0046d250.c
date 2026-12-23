// MATCH: exact
// Oracle function at virtual address 0x0046d250.

#include "chassis.h"

int pack_car_setup(int buffer, int team, int seat)
{
    struct chassis *car_chassis;
    int f;

    car_chassis = &chassis[team][seat];
    *(int *)(buffer) = team;
    buffer += 4;
    *(int *)(buffer) = seat;
    buffer += 4;
    *(int *)(buffer) = 7;
    buffer += 4;
    *(int *)(buffer) = car_chassis->gears;
    buffer += 4;
    for (f = 0; f < 7; f++) {
        *(int *)(buffer) = car_chassis->gear_ratio[f];
        buffer += 4;
    }
    *(int *)(buffer) = car_chassis->tyre_pressure;
    buffer += 4;
    *(int *)(buffer) = car_chassis->front_wing;
    buffer += 4;
    *(int *)(buffer) = car_chassis->rear_wing;
    buffer += 4;
    *(int *)(buffer) = car_chassis->tyre_pressure;
    buffer += 4;
    *(int *)(buffer) = car_chassis->centre_of_gravity;
    buffer += 4;
    *(int *)(buffer) = car_chassis->ballast;
    buffer += 4;
    *(int *)(buffer) = car_chassis->weight;
    buffer += 4;
    *(int *)(buffer) = car_chassis->brake_balance;
    buffer += 4;
    *(int *)(buffer) = car_chassis->suspension[0];
    buffer += 4;
    *(int *)(buffer) = car_chassis->suspension[1];
    buffer += 4;
    *(int *)(buffer) = car_chassis->suspension[2];
    buffer += 4;
    *(int *)(buffer) = car_chassis->suspension[3];
    buffer += 4;
    return buffer;
}
