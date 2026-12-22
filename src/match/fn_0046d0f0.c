// MATCH: exact
// Oracle function at virtual address 0x0046d0f0.

#include "chassis.h"

int unpack_car_setup(int buffer)
{
    int the_team;
    int part;

    the_team = *(int *)(buffer);
    buffer += 4;
    part = (int)(chassis[the_team][(&*(int *)(buffer))[0]].part);
    buffer += 4;
    the_team = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x2a) = *(int *)(buffer);
    buffer += 4;
    for (the_team = 0; the_team < 7; the_team++) {
        *(short *)(part + the_team * 2 + 0x1c) = *(int *)(buffer);
        buffer += 4;
    }
    *(short *)(part + 0x1a) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x16) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x18) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x1a) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x72) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x76) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x74) = *(int *)(buffer);
    buffer += 4;
    *(short *)(part + 0x2c) = *(int *)(buffer);
    buffer += 4;
    *(char *)(part + 0x89) = *(char *)(buffer);
    buffer += 4;
    *(char *)(part + 0x8a) = *(char *)(buffer);
    buffer += 4;
    *(char *)(part + 0x8b) = *(char *)(buffer);
    buffer += 4;
    *(char *)(part + 0x8c) = *(char *)(buffer);
    buffer += 4;
    return buffer;
}
