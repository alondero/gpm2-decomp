// MATCH: exact
// Oracle function at virtual address 0x005022a0.

void send_packet();

void FUN_005022a0(int param_1, int param_2, int param_3)
{
    int data[3];

    data[0] = param_1;
    data[1] = param_2;
    data[2] = param_3;
    send_packet(0x35, 0, 0xfc, 0, data, 0xc);
}
