// MATCH: exact
// Oracle function at virtual address 0x0046f080.

#include "chassis.h"

extern int network_mode;
int send_packet();

void FUN_0046f080(int param_1, int param_2)
{
    char aa[4];

    if (network_mode != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = *((char *)&chassis[param_1][0].front_wing + param_2 * 144);
        aa[3] = *((char *)&chassis[param_1][0].rear_wing + param_2 * 144);
        send_packet(0x6a, 0, 0xfe, 0, aa, 4);
    }
}
