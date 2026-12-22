// MATCH: exact
// Oracle function at virtual address 0x0050c940.

#include "car.h"

extern short track_points;
extern short DAT_006811a2[];
extern short DAT_006811a4[];
void FUN_0049d630();

void FUN_0050c940(int car, int param_2)
{
    *(short *)(((int)&cars[car]) + 4) = track_points - param_2;
    *(short *)(((int)&cars[car]) + 0x28) = 0;
    *(short *)(((int)&cars[car]) + 0x7a) = 0;
    *(short *)(((int)&cars[car]) + 6) = 8;
    *(short *)(((int)&cars[car]) + 0x1a) = -1;
    cars[car].x = DAT_006811a2[(*(short *)(((int)&cars[car]) + 4) >> 1) * 7] - 4;
    *(short *)(((int)&cars[car]) + 2) = DAT_006811a4[(*(short *)(((int)&cars[car]) + 4) >> 1) * 7] - 4;
    FUN_0049d630(car);
}
