// MATCH: exact
// Oracle function at virtual address 0x00509370.

extern char *packet_write_point;
extern unsigned char packet_length;

void add_packet_byte(char kind)
{
    *packet_write_point = kind;
    packet_write_point++;
    packet_length++;
}
