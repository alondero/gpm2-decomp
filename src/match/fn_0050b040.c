// MATCH: exact
// Oracle function at virtual address 0x0050b040.

#include "network_state.h"

extern unsigned short race_flags;
extern char session_started;
int send_packet();

void set_session_started(int started)
{
    int data;

    if (network.mode != 0 && network.player == 0 && session_started != started && (race_flags & 8) == 0) {
        data = started;
        send_packet(0x88, 0, 0xfe, 0, &data, 4);
    }
    session_started = started;
}
