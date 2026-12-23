// MATCH: exact
// Oracle function at virtual address 0x00533b50.

extern int network_mode;
int send_packet();

void send_link_lobby_packet()
{
    struct {
        int data;
        int kind;
    } this_packet;

    if (network_mode != 0) {
        this_packet.data = 6;
        this_packet.kind = 0;
        send_packet(0x1d, 0, 0xfe, 0, &this_packet.data, 8);
    }
}
