// MATCH: exact
// Oracle function at virtual address 0x00504890.

extern int network_mode;
extern char unsaved_changes;
int send_packet();

void FUN_00504890(int param_1, int param_2, int param_3, int param_4)
{
    char aa[4];

    unsaved_changes = 1;
    if (network_mode != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = param_3;
        aa[3] = param_4;
        send_packet(0x50, 0, 0xfe, 0, aa, 4);
    }
}
