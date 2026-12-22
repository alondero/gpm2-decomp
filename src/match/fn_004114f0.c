// MATCH: exact
// Oracle function at virtual address 0x004114f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int DAT_00589fa8;
extern unsigned char players_ready;
extern unsigned char unsaved_changes;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern char s_Grand_Prix_Manager_2_00715030[];
int load_team_logo(void);
int send_saved_game(unsigned int param_1);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int save_or_load(int mode, char *name);
int show_waiting_notice(void);
int wait_for_network(unsigned int timeout);

void load_saved_game(unsigned char *name)
{
    struct { int string_ptr; unsigned char local_8 [4]; } f;

    f.local_8[0] = 0;
    if (name == (unsigned char *)0x0) {
        name = f.local_8;
    }
    if ((network_mode != 0) && (network_player != 0)) {
        LoadStringA(app_instance, 0x3b20, &text_buffer, 0xff);
        *(int *)&f.string_ptr = (int)&text_buffer;
        show_message(main_window, *(int *)&f.string_ptr, s_Grand_Prix_Manager_2_00715030, 0);
    }
    else {
        DAT_00589fa8 = 1;
        if (save_or_load(8, name) == 0) {
            if ((network_mode != 0) && (network_player == 0)) {
                players_ready = 1;
                wait_for_network(2000);
                send_saved_game(0x20);
                if (network_mode == 2) {
                    wait_for_network(2000);
                    show_waiting_notice();
                }
                else {
                }
            }
            load_team_logo();
            unsaved_changes = 0;
        }
        DAT_00589fa8 = 0;
    }
}
