// MATCH: exact
// Oracle function at virtual address 0x00506750.

extern int link_packet_handler;

void FUN_00506750(int a1)
{
    link_packet_handler = a1;
}
