// MATCH: exact
// Oracle function at virtual address 0x005080b0.

int stop_link_play();
int close_direct_play_session();

void close_link_play()
{
    close_direct_play_session();
    stop_link_play();
}
