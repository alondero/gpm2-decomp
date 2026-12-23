// MATCH: exact
#include "network_state.h"
#include "message_type.h"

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
        send_packet(MSG_SHOW_PAGE, 0, TO_EVERYONE, 0, &page_packet.page, 8);
    }
}
