// MATCH: exact
// Oracle function at virtual address 0x0046d250.

#include "chassis.h"

int FUN_0046d250(int param_1, int team, int seat)
{
#pragma pack(push, 1)
    struct {
        int part;
        int i;
    } _f;
#pragma pack(pop)

    _f.part = (int)(chassis[team][seat].part);
    *(int *)(param_1) = team;
    param_1 += 4;
    *(int *)(param_1) = seat;
    param_1 += 4;
    *(int *)(param_1) = 7;
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x2a);
    param_1 += 4;
    for (_f.i = 0; _f.i < 7; _f.i++) {
        *(int *)(param_1) = *(short *)(_f.part + _f.i * 2 + 0x1c);
        param_1 += 4;
    }
    *(int *)(param_1) = *(short *)(_f.part + 0x1a);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x16);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x18);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x1a);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x72);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x76);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x74);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.part + 0x2c);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.part + 0x89);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.part + 0x8a);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.part + 0x8b);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.part + 0x8c);
    param_1 += 4;
    return param_1;
}
