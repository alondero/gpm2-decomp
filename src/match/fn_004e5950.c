// MATCH: exact
// Oracle function at virtual address 0x004e5950.

extern int network_mode;
int add_news();
int send_packet();

void FUN_004e5950(int story, int param_2, int param_3)
{
    int data[3];

    add_news(story, param_2, param_3);
    if (network_mode != 0) {
        data[0] = story;
        data[1] = param_2;
        data[2] = param_3;
        send_packet(0x51, 0, 0xfe, 0, data, 0xc);
    }
}
