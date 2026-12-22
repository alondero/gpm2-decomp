// MATCH: exact
// Oracle function at virtual address 0x0046f080.

#include "chassis.h"

extern int network_mode;
int send_packet();

void FUN_0046f080(int team, int param_2)
{
    char data[4];

    if (network_mode != 0) {
        data[0] = team;
        data[1] = param_2;
        data[2] = *((char *)&chassis[team][0].front_wing + param_2 * 144);
        data[3] = *((char *)&chassis[team][0].rear_wing + param_2 * 144);
        send_packet(0x6a, 0, 0xfe, 0, data, 4);
    }
}
