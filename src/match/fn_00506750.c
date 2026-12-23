// MATCH: exact
// Oracle function at virtual address 0x00506750.

extern int link_packet_handler;

void set_link_packet_handler(int handler)
{
    link_packet_handler = handler;
}
