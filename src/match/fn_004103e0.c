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
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int start_race_clock(void);
int close_windows(void);
int hide_windows(void);
int show_windows(void);
int FUN_004f8bf0(void);
int FUN_004f8c20(void);
int sprintf();
int strcat();

int FUN_004103e0(void)
{
    struct {
        char *title4;
        char *title3;
        char *title2;
        char *title1;
        int result;
        char text[500];
    } s;

    if (DAT_00715410 != 0) {
        return 2;
    }
    DAT_00715410 = 1;
    hide_windows();
    FUN_004f8bf0();
    LoadStringA(app_instance, 0x128e, &text_buffer, 0xff);
    s.title1 = &text_buffer;
    sprintf(s.text, &DAT_00715be8, s.title1);
    if (unsaved_changes != 0) {
        strcat(s.text, &DAT_00715bec);
        LoadStringA(app_instance, 0x3b81, &text_buffer, 0xff);
        s.title2 = &text_buffer;
        strcat(s.text, s.title2);
    }
    strcat(s.text, &DAT_00715bf0);
    LoadStringA(app_instance, 0x251c, &text_buffer, 0xff);
    s.title3 = &text_buffer;
    strcat(s.text, s.title3);
    LoadStringA(app_instance, 0x12ef, &title_buffer, 0xff);
    s.title4 = &title_buffer;
    s.result = show_message(main_window, s.text, s.title4, 0x31);
    if (s.result == 2) {
        FUN_004f8c20();
        show_windows();
    }
    else {
        close_windows();
    }
    if ((session_type != 0) || ((race_flags & 8) != 0)) {
        start_race_clock();
    }
    DAT_00715410 = 0;
    return s.result;
}
