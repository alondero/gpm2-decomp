// MATCH: exact
// Oracle function at virtual address 0x0046efc0.

#include "team.h"

extern int network_player;
extern int network_mode;
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);

void FUN_0046efc0(unsigned int param_1, unsigned int param_2)
{
    struct {
        int counter;
        unsigned char data[8];
        int unused;
    } local_10;

    if (((network_mode != 0) && (network_player == 0)) && (teams[param_1].control == 1))
    {
        local_10.data[0] = (unsigned char)param_1;
        local_10.data[1] = (unsigned char)param_2;
        for (local_10.counter = 0; local_10.counter < 6; local_10.counter = local_10.counter + 1) {
            local_10.data[local_10.counter + 2] = teams[param_1].field_e48[local_10.counter][param_2];
        }
        send_packet(0x77, 0, param_1, 0, &local_10.data[0], 10);
    }
}
