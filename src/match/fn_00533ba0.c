// MATCH: exact
extern int network_mode;
int send_packet();

void FUN_00533ba0(int value)
{
    int pp;
    int mm;

    if (network_mode != 0) {
        mm = 10;
        pp = value;
        send_packet(0x1d, 0, 0xfb, 0, &mm, 8);
    }
}
