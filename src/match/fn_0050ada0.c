// MATCH: exact
// Oracle function at virtual address 0x0050ada0.

extern int player_team;
int send_packet();

void send_packet_251()
{
    send_packet(0xfb, 0, 0xfd, 0, &player_team, 2);
}
