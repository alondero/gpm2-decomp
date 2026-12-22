// MATCH: exact
// Oracle function at virtual address 0x005040e0.

extern int network_player;
extern int network_mode;
extern int (*link_packet_handler)(char *, int);
void send_own_team_to_master();

void send_own_team()
{
    char aa[20];

    if (network_mode != 0) {
        if (network_player == 0) {
            *(int *)(aa + 2) = 0x4f;
            *(int *)(aa + 10) = 0;
            link_packet_handler(aa, 0);
        } else {
            send_own_team_to_master();
        }
    }
}
