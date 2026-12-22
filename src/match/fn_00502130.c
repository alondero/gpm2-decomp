// MATCH: exact
// Oracle function at virtual address 0x00502130.

extern char app_title[];
extern int network_player;
extern short player_team;
extern unsigned char text_buffer[];
extern int app_instance;
extern int main_window;
extern unsigned char page_background;
void reset_serial_link();
void load_team_logo();
void close_notice();
void next_event();
int find_ended_team();
void end_careers();
void announce_next_race();
void resume_saved_session();
int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void finish_link_wait(int command)
{
    char *text;

    reset_serial_link();
    player_team = network_player;
    load_team_logo();
    close_notice();
    switch (command) {
    case 0x58:
        next_event();
    case 0x59:
        close_notice();
        break;
    case 0x6f:
        break;
    case 0x20:
        if (network_player != 0) {
            LoadStringA(app_instance, 0x3b5e, (char *)text_buffer, 0xff);
            text = (char *)text_buffer;
            show_message(main_window, text, app_title, 0);
        }
        page_background = 0xff;
        resume_saved_session();
        break;
    case 0x70:
        close_notice();
        if (find_ended_team() != -1) {
            end_careers();
        } else {
            announce_next_race();
        }
        break;
    default:
        page_background = 0xff;
        resume_saved_session();
        break;
    }
}
