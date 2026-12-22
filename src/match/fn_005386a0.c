// MATCH: exact
// Oracle function at virtual address 0x005386a0.

extern char chosen_game_identifier[];
extern int game_identifier;
extern int direct_play_host_left;
extern char enough_players;
extern int network_players;
extern int network_mode;
extern int network_game;
int create_network_game();
void start_link_poll_timer();

int start_direct_play()
{
    int pp;

    enough_players = 0;
    network_players = 0;
    network_game = 0;
    network_players = 0;
    direct_play_host_left = 0;
    game_identifier = (int)chosen_game_identifier;
    pp = create_network_game(chosen_game_identifier);
    if (pp < 0) {
        return 0;
    }
    start_link_poll_timer(0);
    network_mode = 2;
    return 1;
}
