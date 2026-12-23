// MATCH: exact
#include "network_state.h"

int send_packet();

void send_view_5(int value)
{
    struct {
        int data;
        int this_team;
    } this_packet;

    if (network.mode != 0) {
        this_packet.data = 5;
        this_packet.this_team = value;
        send_packet(0x1d, 0, 0xfb, 0, &this_packet.data, 8);
    }
}
