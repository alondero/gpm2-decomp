// MATCH: exact
// Oracle function at virtual address 0x00504130.

extern short player_team;
void send_team_file();

void send_own_team_to_master()
{
    send_team_file(0xfc, player_team, 0x4f);
}
