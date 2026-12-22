// MATCH: exact
// Oracle function at virtual address 0x0046d250.

#include "chassis.h"

int pack_car_setup(int buffer, int team, int seat)
{
    int this_part;
    int f;

    this_part = (int)(chassis[team][seat].part);
    *(int *)(buffer) = team;
    buffer += 4;
    *(int *)(buffer) = seat;
    buffer += 4;
    *(int *)(buffer) = 7;
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x2a);
    buffer += 4;
    for (f = 0; f < 7; f++) {
        *(int *)(buffer) = *(short *)(this_part + f * 2 + 0x1c);
        buffer += 4;
    }
    *(int *)(buffer) = *(short *)(this_part + 0x1a);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x16);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x18);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x1a);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x72);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x76);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x74);
    buffer += 4;
    *(int *)(buffer) = *(short *)(this_part + 0x2c);
    buffer += 4;
    *(int *)(buffer) = *(unsigned char *)(this_part + 0x89);
    buffer += 4;
    *(int *)(buffer) = *(unsigned char *)(this_part + 0x8a);
    buffer += 4;
    *(int *)(buffer) = *(unsigned char *)(this_part + 0x8b);
    buffer += 4;
    *(int *)(buffer) = *(unsigned char *)(this_part + 0x8c);
    buffer += 4;
    return buffer;
}
