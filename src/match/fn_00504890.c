// MATCH: exact
// Oracle function at virtual address 0x00504890.

extern int network_mode;
extern char unsaved_changes;
int send_packet();

void send_staff_change(int team, int param_2, int param_3, int param_4)
{
    char data[4];

    unsaved_changes = 1;
    if (network_mode != 0) {
        data[0] = team;
        data[1] = param_2;
        data[2] = param_3;
        data[3] = param_4;
        send_packet(0x50, 0, 0xfe, 0, data, 4);
    }
}
