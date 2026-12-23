// MATCH: exact
// Oracle function at virtual address 0x00538940.

extern int own_direct_play_player;
int destroy_direct_play_player(int);
void stop_link_poll_timer();

int close_direct_play_session()
{
    int result;

    result = destroy_direct_play_player(own_direct_play_player);
    stop_link_poll_timer();
    if (result < 0) {
        return 0;
    }
    return 1;
}
