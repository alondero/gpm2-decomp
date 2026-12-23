// MATCH: exact
#include "network_state.h"

int send_packet();

void send_view_5(int value)
{
    struct {
        int page;
        int team;
    } page_packet;

    if (network.mode != 0) {
        page_packet.page = 5;
        page_packet.team = value;
        send_packet(0x1d, 0, 0xfb, 0, &page_packet.page, 8);
    }
}
