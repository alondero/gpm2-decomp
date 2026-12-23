// MATCH: exact
// Oracle function at virtual address 0x00504ca0.

#include "network_state.h"

extern int menus_are_on[];
extern int link_is_blocked;
int close_chat_window();
int send_packet();

int tell_players_leaving()
{
    close_chat_window();
    if (network.mode != 0) {
        send_packet(0x12, 0, 0xfe, 0, menus_are_on, 1);
    }
    link_is_blocked = 0;
    return 1;
}
