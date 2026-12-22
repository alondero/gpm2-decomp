// MATCH: exact
// Oracle function at virtual address 0x0050ada0.

extern int player_team;
int send_packet();

void FUN_0050ada0()
{
    send_packet(0xfb, 0, 0xfd, 0, &player_team, 2);
}
