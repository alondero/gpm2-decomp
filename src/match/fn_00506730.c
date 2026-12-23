// MATCH: exact
// Oracle function at virtual address 0x00506730.


#include "network_state.h"

void set_link_event_handler(int handler)
{
    network.event_handler = handler;
}
