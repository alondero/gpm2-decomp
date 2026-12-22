// MATCH: exact
extern int network_mode;
int send_packet();

void FUN_00533c40()
{
    int pp;
    int data;

    if (network_mode != 0) {
        data = 9;
        pp = 0;
        send_packet(0x1d, 0, 0xfe, 0, &data, 8);
    }
}
