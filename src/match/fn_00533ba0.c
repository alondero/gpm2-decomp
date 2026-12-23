// MATCH: exact
#include "network_state.h"

int send_packet();

void send_view_10(int value)
{
    struct {
        int data;
        int the_player;
    } this_packet;

    if (network.mode != 0) {
        this_packet.data = 10;
        this_packet.the_player = value;
        send_packet(0x1d, 0, 0xfb, 0, &this_packet.data, 8);
    }
}
