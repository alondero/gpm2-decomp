// MATCH: exact
// Oracle function at virtual address 0x004a0930.

#include "car.h"

extern short DAT_0066d3b4;

int FUN_004a0930(int param_1, int param_2)
{
    int iVar1;

    if (param_2 == -1) {
        return 100;
    }
    if (cars[param_2].track_position <
        cars[param_1].track_position) {
        iVar1 = ((int)cars[param_2].track_position + (int)DAT_0066d3b4) -
            (int)cars[param_1].track_position;
    }
    else {
        iVar1 = (int)cars[param_2].track_position -
            (int)cars[param_1].track_position;
    }
    return iVar1;
}
