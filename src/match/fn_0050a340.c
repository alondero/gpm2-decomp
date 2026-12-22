// MATCH: exact
// Oracle function at virtual address 0x0050a340.

extern int network_mode;
void send_packet();

void FUN_0050a340(int param_1, int param_2, int param_3, int param_4)
{
    int aa[3];

    if (network_mode != 0) {
        aa[0] = param_2;
        aa[1] = param_3;
        aa[2] = param_4;
        send_packet(0x60, 0, param_1, 0, aa, 0xc);
    }
}
