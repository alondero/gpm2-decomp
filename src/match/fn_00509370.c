// MATCH: exact
// Oracle function at virtual address 0x00509370.

#include "network_state.h"

extern char *packet_write_point;

void add_packet_byte(char kind)
{
    *packet_write_point = kind;
    packet_write_point++;
    network.packet_length++;
}
