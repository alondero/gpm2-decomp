// MATCH: exact
// Oracle function at virtual address 0x005040e0.

#include "network_state.h"

void send_own_team_to_master();

void send_own_team()
{
    char packet[20];

    if (network.mode != 0) {
        if (network.player == 0) {
            *(int *)(packet + 2) = 0x4f;
            *(int *)(packet + 10) = 0;
            network.packet_handler(packet, 0);
        } else {
            send_own_team_to_master();
        }
    }
}
