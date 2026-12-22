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
extern unsigned char DAT_00715410;
extern unsigned char DAT_00715be8;
extern unsigned char DAT_00715bec;
extern unsigned char DAT_00715bf0;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int start_race_clock(void);
int close_windows(void);
int hide_windows(void);
int show_windows(void);
int lower_windows_count(void);
int raise_windows_count(void);
int sprintf();
int strcat();

int FUN_004103e0(void)
{
    int result_4;
    char this_text[500];
    char *this_title3;
    char *this_title4;
    char *this_title2;
    char *this_title1;

    if (DAT_00715410 != 0) {
        return 2;
    }
    DAT_00715410 = 1;
    hide_windows();
    lower_windows_count();
    LoadStringA(app_instance, 0x128e, &text_buffer, 0xff);
    this_title1 = &text_buffer;
    sprintf(this_text, &DAT_00715be8, this_title1);
    if (unsaved_changes != 0) {
        strcat(this_text, &DAT_00715bec);
        LoadStringA(app_instance, 0x3b81, &text_buffer, 0xff);
        this_title2 = &text_buffer;
        strcat(this_text, this_title2);
    }
    strcat(this_text, &DAT_00715bf0);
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
    DAT_00715410 = 0;
    return result_4;
}
