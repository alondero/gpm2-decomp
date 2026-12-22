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
int FUN_004118c0(int param_1);
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_0042cc20(void);
int show_career_options_page(void);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int resume_race_clock(void);
int fade_to_black(code *param_1);
int close_windows(void);

void FUN_004117b0(void)
{
    int iVar1;
    int ff;
    int ss;

    LoadStringA(app_instance, 0x12ed, &title_buffer, 0xff);
    ff = (int)&title_buffer;
    LoadStringA(app_instance, 0x12ec, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    if (show_message(main_window, ss, ff, 0x31) == 1) {
        if (network_mode != 0) {
            FUN_004118c0(0);
        }
        else {
            close_windows();
            GetSystemMenu(main_window, 1);
            iVar1 = palette_is_black();
            if (iVar1 != 0) {
                fade_to_black(no_key_action);
            }
            FUN_0042cc20();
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
