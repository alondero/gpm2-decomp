// MATCH: exact
// Oracle function at virtual address 0x00533b50.

extern int network_mode;
int send_packet();

void FUN_00533b50()
{
    int pp;
    int mm;

    if (network_mode != 0) {
        mm = 6;
        pp = 0;
        send_packet(0x1d, 0, 0xfe, 0, &mm, 8);
    }
}
