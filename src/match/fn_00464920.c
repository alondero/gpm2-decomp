// MATCH: exact
// Oracle function at virtual address 0x00464920.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_1;
extern int page_choice_3;
extern int DAT_006b7414;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_acquire_part_panel(void);
int FUN_004641b0(int param_1, int param_2);
unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_00464bd0(int param_1, int param_2, int param_3, unsigned char param_4);
int FUN_00477e50(void);
int FUN_004e5950(unsigned int param_1, unsigned int param_2, unsigned int param_3);

void FUN_00464920(void)
{
    int ff;
    int ss;

    if (panel_control == 1) {
        close_panel(0);
        FUN_00464a80(page_choice_1, (int)player_team, page_choice_3);
        FUN_00464a80((int)player_team, page_choice_1, DAT_006b7414);
        FUN_00464bd0(page_choice_1, (int)player_team, page_choice_3, 1);
        FUN_00464bd0((int)player_team, page_choice_1, DAT_006b7414, 0);
        FUN_004e5950(0x25, page_choice_1, (int)player_team);
        LoadStringA(app_instance, 0x1ef0, &title_buffer, 0xff);
        ff = (int)&title_buffer;
        LoadStringA(app_instance, 0x960, &text_buffer, 0xff);
        ss = (int)&text_buffer;
        show_message(main_window, ss, ff, 0);
        close_panel(4);
        FUN_004641b0((int)player_team, page_choice_3);
        FUN_00477e50();
    }
    else if (panel_control == 0) {
        close_panel(4);
        show_acquire_part_panel();
    }
}
