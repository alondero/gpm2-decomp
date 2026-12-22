// MATCH: exact
// Oracle function at virtual address 0x0046f100.

#include "chassis.h"

extern int network_mode;
int send_packet();

void FUN_0046f100(int team, int param_2)
{
    int data[3];

    if (network_mode != 0) {
        data[0] = team;
        data[1] = param_2;
        data[2] = *(short *)((char *)&chassis[team][0].tyre_pressure + param_2 * 144);
        send_packet(0x6c, 0, 0xfe, 0, data, 0xc);
    }
}
