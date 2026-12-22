// MATCH: exact
// Oracle function at virtual address 0x00527040.

extern int network_player;
extern int network_mode;
extern short page_context;
extern unsigned char session_type;
void hide_windows();
void lower_windows_count();
void close_notice();
void send_view_10();

void hide_race_windows()
{
    if (session_type != 0) {
        lower_windows_count();
        hide_windows();
        close_notice();
        if (network_mode != 0) {
            if (page_context != 5) {
                send_view_10(network_player);
            }
        }
    }
}
