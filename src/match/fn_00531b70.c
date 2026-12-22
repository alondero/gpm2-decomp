// MATCH: exact
// Oracle function at virtual address 0x00531b70.

extern int network_player;
extern int network_mode;
extern unsigned short DAT_0066e508;
int send_packet();
int strcpy();
int strchr();
int strlen();

void FUN_00531b70(int type, int target, int unused, char *first, char *second, int extra)
{
    char packet[252];

    if (network_mode != 0 && network_player == 0 && (DAT_0066e508 & 8) == 0) {
        packet[0] = type;
        packet[1] = extra;
        strcpy(packet + 2, first);
        strcpy(strchr(packet + 2, 0) + 1, second);
        send_packet(0x34, 0, target, 0, packet, strlen(second) + strlen(first) + 4);
    }
}
