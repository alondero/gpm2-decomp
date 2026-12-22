// MATCH: exact
// Oracle function at virtual address 0x0050ad70.

extern int player_team;
int send_packet();

void FUN_0050ad70()
{
    send_packet(0xfa, 0, 0xfd, 0, &player_team, 2);
}
