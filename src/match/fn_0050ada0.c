// MATCH: exact
// Oracle function at virtual address 0x0050ada0.

#include "message_type.h"

extern int player_team;
int send_packet();

void send_packet_251()
{
    send_packet(MSG_STOP_TIMER, 0, TO_GUESTS, 0, &player_team, 2);
}
