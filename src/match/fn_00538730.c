// MATCH: exact
// Oracle function at virtual address 0x00538730.

extern int network_player;
extern int network_players;
extern int network_mode;
void close_direct_play_session();
int FUN_00537f10();
int FUN_005384a0();

int stop_link_play()
{
    int pp;
    int mm;

    close_direct_play_session();
    pp = FUN_00537f10();
    network_mode = 0;
    network_players = 0;
    if (network_player != 0) {
        return 1;
    }
    mm = FUN_005384a0();
    if (pp < 0 || mm < 0) {
        return 0;
    }
    return 1;
}
