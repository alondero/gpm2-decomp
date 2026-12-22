// MATCH: exact
// Oracle function at virtual address 0x00448630.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00697434;
extern char text_buffer;
extern char ui_mode;
extern int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
int close_panel(unsigned char param_1);
int draw_team_to_play_panel(void);
int team_to_play_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_team_to_play_panel(unsigned int param_1)
{
    int iVar1;

    if (ui_mode == '\n') {
        close_panel(4);
    }
    LoadStringA(app_instance, 0x127d, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x140, 0x8c, 0, draw_team_to_play_panel, team_to_play_panel_action);
    add_customise_buttons(1);
    show_panel(0);
    MessageBeep(0x10);
    DAT_00697434 = param_1;
}
