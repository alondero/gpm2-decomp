// MATCH: exact
extern int network_mode;
int send_packet();

void send_view_10(int value)
{
    int the_player;
    int data;

    if (network_mode != 0) {
        data = 10;
        the_player = value;
        send_packet(0x1d, 0, 0xfb, 0, &data, 8);
    }
}
