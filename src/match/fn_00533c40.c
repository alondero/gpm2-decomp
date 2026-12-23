// MATCH: exact
#include "network_state.h"

int send_packet();

void send_view_9()
{
    struct {
        int page;
        int value;
    } page_packet;

    if (network.mode != 0) {
        page_packet.page = 9;
        page_packet.value = 0;
        send_packet(0x1d, 0, 0xfe, 0, &page_packet.page, 8);
    }
}
