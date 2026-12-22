// MATCH: exact
extern int network_mode;
int send_packet();

void send_view_9()
{
    struct {
        int data;
        int pp;
    } this_packet;

    if (network_mode != 0) {
        this_packet.data = 9;
        this_packet.pp = 0;
        send_packet(0x1d, 0, 0xfe, 0, &this_packet.data, 8);
    }
}
