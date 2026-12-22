// MATCH: exact
// Oracle function at virtual address 0x0050b040.

extern int network_player;
extern int network_mode;
extern unsigned short race_flags;
extern char session_started;
int send_packet();

void set_session_started(int param_1)
{
    int data;

    if (network_mode != 0 && network_player == 0 && session_started != param_1 && (race_flags & 8) == 0) {
        data = param_1;
        send_packet(0x88, 0, 0xfe, 0, &data, 4);
    }
    session_started = param_1;
}
