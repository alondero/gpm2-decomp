// MATCH: exact
// Oracle function at virtual address 0x0046f100.

#include "chassis.h"

extern int network_mode;
int send_packet();

void FUN_0046f100(int param_1, int param_2)
{
    int aa[3];

    if (network_mode != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = *(short *)((char *)&chassis[param_1][0].tyre_pressure + param_2 * 144);
        send_packet(0x6c, 0, 0xfe, 0, aa, 0xc);
    }
}
