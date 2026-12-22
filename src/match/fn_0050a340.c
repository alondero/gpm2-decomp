// MATCH: exact
// Oracle function at virtual address 0x0050a340.

extern int network_mode;
void send_packet();

void send_save_choice(int target, int first, int second, int third)
{
    int data[3];

    if (network_mode != 0) {
        data[0] = first;
        data[1] = second;
        data[2] = third;
        send_packet(0x60, 0, target, 0, data, 0xc);
    }
}
