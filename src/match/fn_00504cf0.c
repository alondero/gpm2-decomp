// MATCH: exact
// Oracle function at virtual address 0x00504cf0.

extern int link_window;
extern int network_player;
extern int network_mode;
extern int main_window;
int stop_link_timer();
int close_chat_window();
int close_link_play();
void stop_notice_timer();
__declspec(dllimport) int __stdcall KillTimer(int, int);

int leave_network_game()
{
    close_chat_window();
    stop_link_timer();
    stop_notice_timer();
    KillTimer(link_window, 0x11);
    KillTimer(link_window, 1);
    if (network_mode == 2 && network_player != 0) {
        KillTimer(main_window, 0x1e);
    }
    close_link_play();
    network_mode = 0;
    return 1;
}
