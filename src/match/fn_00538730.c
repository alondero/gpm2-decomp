// MATCH: exact
// Oracle function at virtual address 0x00538730.

extern int network_player;
extern int network_players;
extern int network_mode;
void close_direct_play_session();
int close_network_game();
int release_network_game();

int stop_link_play()
{
    int pp;
    int mm;

    close_direct_play_session();
    pp = close_network_game();
    network_mode = 0;
    network_players = 0;
    if (network_player != 0) {
        return 1;
    }
    mm = release_network_game();
    if (pp < 0 || mm < 0) {
        return 0;
    }
    return 1;
}
