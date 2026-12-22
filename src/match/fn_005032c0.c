// MATCH: exact
// Oracle function at virtual address 0x005032c0.

int swap_teams();

void swap_player_teams(int team, int other_team)
{
    swap_teams(other_team, team);
}
