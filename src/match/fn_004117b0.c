// MATCH: exact
// Oracle function at virtual address 0x004117b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern unsigned int network_mode;
extern unsigned char session_type;
extern char session_started;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern char s_dumgame_pcx_00715c18[];
int no_key_action(void);
int palette_is_black(void);
int leave_link_game(int param_1);
int load_backdrop(char *name, unsigned int flags);
int reset_game_data(void);
int show_career_options_page(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int resume_race_clock(void);
int fade_to_black(code *callback);
int close_windows(void);

void confirm_restart(void)
{
    int iVar1;
    int title_k;
    int text_7;

    LoadStringA(app_instance, 0x12ed, &title_buffer, 0xff);
    title_k = (int)&title_buffer;
    LoadStringA(app_instance, 0x12ec, &text_buffer, 0xff);
    text_7 = (int)&text_buffer;
    if (show_message(main_window, text_7, title_k, 0x31) == 1) {
        if (network_mode != 0) {
            leave_link_game(0);
        }
        else {
            close_windows();
            GetSystemMenu(main_window, 1);
            iVar1 = palette_is_black();
            if (iVar1 != 0) {
                fade_to_black(no_key_action);
            }
            reset_game_data();
            show_career_options_page();
            if (iVar1 != 0) {
                load_backdrop(s_dumgame_pcx_00715c18, 0x104);
            }
        }
    }
    else if ((session_type != 0) && (session_started == 1)) {
        resume_race_clock();
    }
}
