// MATCH: exact
// Oracle function at virtual address 0x00531840.

#include "car.h"

int send_packet();
int FUN_00531720();

void FUN_00531840(int param_1, int param_2)
{
    char aa[24];

    aa[0] = param_2;
    FUN_00531720((int)&cars[param_2], &aa[1]);
    send_packet(0x1e, 0, param_1, 0, aa, 0x17);
}
