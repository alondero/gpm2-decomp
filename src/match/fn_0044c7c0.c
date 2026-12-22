// MATCH: exact
// Oracle function at virtual address 0x0044c7c0.

void send_packet();

void FUN_0044c7c0(int param_1)
{
    int data;

    if (param_1 == 0) {
        send_packet(0xf, 0, 0xfe, 0, &data, 1);
    }
}
