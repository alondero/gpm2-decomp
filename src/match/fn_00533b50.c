// MATCH: exact
// Oracle function at virtual address 0x00533b50.

#include "network_state.h"

int send_packet();

void send_link_lobby_packet()
{
    struct {
        int page;
        int value;
    } page_packet;

    if (network.mode != 0) {
        page_packet.page = 6;
        page_packet.value = 0;
        send_packet(0x1d, 0, 0xfe, 0, &page_packet.page, 8);
    }
}
