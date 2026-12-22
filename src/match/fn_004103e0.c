// MATCH: exact
// Oracle function at virtual address 0x004103e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#include <windows.h>
#undef sprintf
#undef strcat

extern unsigned char session_type;
extern unsigned short race_flags;
extern unsigned char unsaved_changes;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char exit_was_asked;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int start_race_clock(void);
int close_windows(void);
int hide_windows(void);
int show_windows(void);
int lower_windows_count(void);
int raise_windows_count(void);
int sprintf();
int strcat();

int ask_to_exit(void)
{
    int result_4;
    char this_text[500];
    char *this_title3;
    char *this_title4;
    char *this_title2;
    char *this_title1;

    if (exit_was_asked != 0) {
        return 2;
    }
    exit_was_asked = 1;
    hide_windows();
    lower_windows_count();
    LoadStringA(app_instance, 0x128e, &text_buffer, 0xff);
    this_title1 = &text_buffer;
    sprintf(this_text, "%s", this_title1);
    if (unsaved_changes != 0) {
        strcat(this_text, "\n\n");
        LoadStringA(app_instance, 0x3b81, &text_buffer, 0xff);
        this_title2 = &text_buffer;
        strcat(this_text, this_title2);
    }
    strcat(this_text, "\n\n");
    LoadStringA(app_instance, 0x251c, &text_buffer, 0xff);
    this_title3 = &text_buffer;
    strcat(this_text, this_title3);
    LoadStringA(app_instance, 0x12ef, &title_buffer, 0xff);
    this_title4 = &title_buffer;
    result_4 = show_message(main_window, this_text, this_title4, 0x31);
    if (result_4 == 2) {
        raise_windows_count();
        show_windows();
    }
    else {
        close_windows();
    }
    if ((session_type != 0) || ((race_flags & 8) != 0)) {
        start_race_clock();
    }
    exit_was_asked = 0;
    return result_4;
}
