// MATCH: exact
// Oracle function at virtual address 0x00448630.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int team_to_play_kind;
extern char text_buffer;
extern char ui_mode;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int draw_team_to_play_panel(void);
int team_to_play_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_team_to_play_panel(unsigned int param_1)
{
    int title;

    if (ui_mode == '\n') {
        close_panel(4);
    }
    LoadStringA(app_instance, 0x127d, &text_buffer, 0xff);
    title = (int)&text_buffer;
    open_panel(title, 0x140, 0x8c, 0, draw_team_to_play_panel, team_to_play_panel_action);
    add_customise_buttons(1);
    show_panel(0);
    MessageBeep(0x10);
    team_to_play_kind = param_1;
}
