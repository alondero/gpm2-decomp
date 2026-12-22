// MATCH: exact
// Oracle function at virtual address 0x00531b70.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned short DAT_0066e508;
int FUN_00506c40();
int strcpy();
int strchr();
int strlen();

void FUN_00531b70(int type, int target, int unused, char *first, char *second, int extra)
{
    char packet[252];

    if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0 && (DAT_0066e508 & 8) == 0) {
        packet[0] = type;
        packet[1] = extra;
        strcpy(packet + 2, first);
        strcpy(strchr(packet + 2, 0) + 1, second);
        FUN_00506c40(0x34, 0, target, 0, packet, strlen(second) + strlen(first) + 4);
    }
}
