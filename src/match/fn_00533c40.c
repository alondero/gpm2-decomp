// MATCH: exact
#include "network_state.h"

int send_packet();

void send_view_9()
{
    struct {
        int data;
        int view;
    } this_packet;

    if (network.mode != 0) {
        this_packet.data = 9;
        this_packet.view = 0;
        send_packet(0x1d, 0, 0xfe, 0, &this_packet.data, 8);
    }
}
