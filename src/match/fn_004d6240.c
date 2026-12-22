// MATCH: exact
// Oracle function at virtual address 0x004d6240.

extern int DAT_005c9490;
extern char DAT_005c94a0[];
void send_packet();
int memcpy();

void FUN_004d6240()
{
    char data[64];

    *(int *)&data[0] = 2;
    *(int *)&data[4] = DAT_005c9490;
    memcpy(&data[8], DAT_005c94a0, 0x30);
    send_packet(0xfe, 0, 0xfb, 0, data, 0x40);
}
