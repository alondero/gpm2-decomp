// MATCH: exact
// Oracle function at virtual address 0x00539830.

extern char network_players;

char player_count(void)
{
    return network_players;
}
