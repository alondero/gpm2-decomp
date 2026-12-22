// MATCH: exact
// Oracle function at virtual address 0x004e5950.

extern int network_mode;
int add_news();
int send_packet();

void FUN_004e5950(int story, int subject, int other_subject)
{
    int data[3];

    add_news(story, subject, other_subject);
    if (network_mode != 0) {
        data[0] = story;
        data[1] = subject;
        data[2] = other_subject;
        send_packet(0x51, 0, 0xfe, 0, data, 0xc);
    }
}
