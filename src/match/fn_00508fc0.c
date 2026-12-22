// MATCH: exact
// Oracle function at virtual address 0x00508fc0.

extern int network_mode;
extern char DAT_0057b4a0[];
int memcpy();
int write_link_packet();
int send_packet();

void send_fast_packet(int type, int data, int size, int param_4)
{
    if (network_mode == 0x63 || network_mode == 1) {
        DAT_0057b4a0[0] = type;
        memcpy(&DAT_0057b4a0[1], data, size);
        if (param_4 != 0) {
            write_link_packet(6, size + 1);
        } else {
            write_link_packet(5, size + 1);
        }
    } else {
        send_packet(type, 0, 0xfe, 0, data, size);
    }
}
