// MATCH: exact
// Oracle function at virtual address 0x0050c940.

#include "car.h"

extern short track_points;
extern short DAT_006811a2[];
extern short DAT_006811a4[];
void FUN_0049d630();

void FUN_0050c940(int param_1, int param_2)
{
    *(short *)(((int)&cars[param_1]) + 4) = track_points - param_2;
    *(short *)(((int)&cars[param_1]) + 0x28) = 0;
    *(short *)(((int)&cars[param_1]) + 0x7a) = 0;
    *(short *)(((int)&cars[param_1]) + 6) = 8;
    *(short *)(((int)&cars[param_1]) + 0x1a) = -1;
    cars[param_1].x = DAT_006811a2[(*(short *)(((int)&cars[param_1]) + 4) >> 1) * 7] - 4;
    *(short *)(((int)&cars[param_1]) + 2) = DAT_006811a4[(*(short *)(((int)&cars[param_1]) + 4) >> 1) * 7] - 4;
    FUN_0049d630(param_1);
}
