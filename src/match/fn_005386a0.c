// MATCH: exact
// Oracle function at virtual address 0x005386a0.

extern char DAT_005487c0[];
extern int DAT_00548778;
extern int DAT_005487d0;
extern char DAT_005487d4;
extern int network_players;
extern int network_mode;
extern int network_game;
int FUN_00537f50();
void start_link_poll_timer();

int FUN_005386a0()
{
    int pp;

    DAT_005487d4 = 0;
    network_players = 0;
    network_game = 0;
    network_players = 0;
    DAT_005487d0 = 0;
    DAT_00548778 = (int)DAT_005487c0;
    pp = FUN_00537f50(DAT_005487c0);
    if (pp < 0) {
        return 0;
    }
    start_link_poll_timer(0);
    network_mode = 2;
    return 1;
}
