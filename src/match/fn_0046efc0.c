// MATCH: exact
// Oracle function at virtual address 0x0046efc0.

#include "team.h"

extern int network_player;
extern int network_mode;
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);

void FUN_0046efc0(unsigned int team, unsigned int seat)
{
    struct {
        int counter;
        unsigned char data[8];
        int unused;
    } local_10;

    if (((network_mode != 0) && (network_player == 0)) && (teams[team].control == 1))
    {
        local_10.data[0] = (unsigned char)team;
        local_10.data[1] = (unsigned char)seat;
        for (local_10.counter = 0; local_10.counter < 6; local_10.counter = local_10.counter + 1) {
            local_10.data[local_10.counter + 2] = teams[team].field_e48[local_10.counter][seat];
        }
        send_packet(0x77, 0, team, 0, &local_10.data[0], 10);
    }
}
