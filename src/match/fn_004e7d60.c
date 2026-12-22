// MATCH: exact
// Oracle function at virtual address 0x004e7d60.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy
#include "control.h"

extern char DAT_005b7980;
extern char DAT_005b7a30;
extern int DAT_005bb144;
extern short page_context;
extern int page_choice_1;
extern char ui_mode;
extern int main_window;
extern int panel_control;
extern int active_control;
extern char DAT_0071ac6c;
extern unsigned char DAT_0071ac70;
extern char DAT_0071ac74;
extern char s_Click_Me_For_A_Cheat__0071afc0[];
int show_main_page(void);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int undim_control(int param_1, int param_2);
int enable_control(int param_1, int param_2);
int icon_bar_action(void);
int next_event(void);
int show_career_end_page(void);
int FUN_004d21d0(void);
int memcpy();

void news_page_action(void)
{
    HMENU hh;
    int local_c;

    if (ui_mode == '\n') {
        local_c = panel_controls[panel_control].value;
    }
    else {
        local_c = page_controls[active_control].value;
    }
    switch(local_c) {
    case 1:
        if (DAT_0071ac70 != 0) {
            DAT_0071ac70 = 0;
            DAT_0071ac6c = DAT_0071ac74;
            memcpy(&DAT_005b7980, &DAT_005b7a30, 0xae);
        }
        enable_control(0, 0);
        if (page_context == 0) {
            show_main_page();
        }
        else if (page_context == 10) {
            next_event();
        }
        else {
            show_career_end_page();
        }
        break;
    case 2:
        page_choice_1 = page_choice_1 + 1;
        if (*(short *)(DAT_005bb144 + 0x3660) - 1 == page_choice_1) {
            dim_control(2, 0);
        }
        undim_control(3, 0);
        show_page(0);
        break;
    case 3:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            dim_control(3, 0);
        }
        undim_control(2, 0);
        show_page(0);
        break;
    case 4:
        hh = GetSystemMenu(main_window, 0);
        AppendMenuA(hh, 0x800, 100, (LPCSTR)0x0);
        AppendMenuA(hh, 0, 100, s_Click_Me_For_A_Cheat__0071afc0);
        break;
    case 5:
        FUN_004d21d0();
        break;
    default:
        icon_bar_action();
        break;
    }
}
