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
extern short DAT_00645d02;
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
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int enable_control(int param_1, int param_2);
int icon_bar_action(void);
int FUN_004c3df0(void);
int FUN_004ce7e0(void);
int FUN_004d21d0(void);
int memcpy();

void FUN_004e7d60(void)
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
        if (DAT_00645d02 == 0) {
            show_main_page();
        }
        else if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_004ce7e0();
        }
        break;
    case 2:
        page_choice_1 = page_choice_1 + 1;
        if (*(short *)(DAT_005bb144 + 0x3660) - 1 == page_choice_1) {
            FUN_0044fe20(2, 0);
        }
        FUN_0044fe90(3, 0);
        show_page(0);
        break;
    case 3:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            FUN_0044fe20(3, 0);
        }
        FUN_0044fe90(2, 0);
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
