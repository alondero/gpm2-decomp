// MATCH: exact
// Oracle function at virtual address 0x004d65c0.

void send_packet();
void FUN_004d6600();

void FUN_004d65c0()
{
    int data;

    data = 4;
    send_packet(0xfc, 0, 0xfe, 0, &data, 4);
    FUN_004d6600();
}
