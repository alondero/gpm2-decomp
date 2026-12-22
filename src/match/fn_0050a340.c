// MATCH: exact
// Oracle function at virtual address 0x0050a340.

extern int network_mode;
void send_packet();

void FUN_0050a340(int target, int param_2, int param_3, int param_4)
{
    int data[3];

    if (network_mode != 0) {
        data[0] = param_2;
        data[1] = param_3;
        data[2] = param_4;
        send_packet(0x60, 0, target, 0, data, 0xc);
    }
}
