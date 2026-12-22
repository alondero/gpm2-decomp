// MATCH: exact
// Oracle function at virtual address 0x005022a0.

void send_packet();

void send_three_numbers(int first, int second, int third)
{
    int data[3];

    data[0] = first;
    data[1] = second;
    data[2] = third;
    send_packet(0x35, 0, 0xfc, 0, data, 0xc);
}
