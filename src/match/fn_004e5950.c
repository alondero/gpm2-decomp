// MATCH: exact
// Oracle function at virtual address 0x004e5950.

extern int network_mode;
int FUN_004e59b0();
int send_packet();

void FUN_004e5950(int param_1, int param_2, int param_3)
{
    int aa[3];

    FUN_004e59b0(param_1, param_2, param_3);
    if (network_mode != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = param_3;
        send_packet(0x51, 0, 0xfe, 0, aa, 0xc);
    }
}
