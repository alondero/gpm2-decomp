// MATCH: exact
// Oracle function at virtual address 0x005270a0.

extern int network_mode;
extern short page_context;
extern unsigned char session_type;
void show_windows();
void FUN_004f8c20();
void send_link_lobby_packet();

void show_race_windows()
{
    if (session_type != 0) {
        FUN_004f8c20();
        show_windows();
        if (network_mode != 0) {
            if (page_context != 5) {
                send_link_lobby_packet();
            }
        }
    }
}
