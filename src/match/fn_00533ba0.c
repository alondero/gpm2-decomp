// MATCH: exact
#include "network_state.h"

int send_packet();

void send_view_10(int value)
{
    struct {
        int page;
        int player;
    } page_packet;

    if (network.mode != 0) {
        page_packet.page = 10;
        page_packet.player = value;
        send_packet(0x1d, 0, 0xfb, 0, &page_packet.page, 8);
    }
}
