// MATCH: exact
// Oracle function at virtual address 0x00509370.

extern char *DAT_0055dba8;
extern unsigned char packet_length;

void add_packet_byte(char kind)
{
    *DAT_0055dba8 = kind;
    DAT_0055dba8++;
    packet_length++;
}
