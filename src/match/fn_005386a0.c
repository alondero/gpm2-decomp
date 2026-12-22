// MATCH: exact
// Oracle function at virtual address 0x005386a0.

extern char DAT_005487c0[];
extern int game_identifier;
extern int DAT_005487d0;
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
    DAT_005487d0 = 0;
    game_identifier = (int)DAT_005487c0;
    pp = create_network_game(DAT_005487c0);
    if (pp < 0) {
        return 0;
    }
    start_link_poll_timer(0);
    network_mode = 2;
    return 1;
}
