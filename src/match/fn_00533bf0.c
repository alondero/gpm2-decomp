// MATCH: exact
extern int network_mode;
int send_packet();

void FUN_00533bf0(int value)
{
    int this_team;
    int data;

    if (network_mode != 0) {
        data = 5;
        this_team = value;
        send_packet(0x1d, 0, 0xfb, 0, &data, 8);
    }
}
