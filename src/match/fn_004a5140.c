// MATCH: exact
// Oracle function at virtual address 0x004a5140.

extern int network_player;
extern int network_mode;
extern int active_control;
int show_transport_page();
int send_packet();

void banned_teams_page_action()
{
    int data;

    if (network_mode != 0 && network_player == 0) {
        data = 0xb;
        send_packet(0x1d, 0, 0xfe, 0, &data, 4);
    }
    if (active_control != 0) {
        show_transport_page();
    }
}
