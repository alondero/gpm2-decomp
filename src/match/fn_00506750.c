// MATCH: exact
// Oracle function at virtual address 0x00506750.


#include "network_state.h"

void set_link_packet_handler(int handler)
{
    network.packet_handler = handler;
}
