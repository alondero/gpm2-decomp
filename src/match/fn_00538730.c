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
    int close_result;
    int release_result;

    close_direct_play_session();
    close_result = close_network_game();
    network_mode = 0;
    network_players = 0;
    if (network_player != 0) {
        return 1;
    }
    release_result = release_network_game();
    if (close_result < 0 || release_result < 0) {
        return 0;
    }
    return 1;
}
