// MATCH: exact
// Oracle function at virtual address 0x0041aef0.

#include "control.h"

extern int page_choice_1;
extern int page_choice_2;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int advance_game(char param_1);
int FUN_00412a40(void);
int FUN_0041ac80(int param_1, int param_2);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int icon_bar_action(void);

void FUN_0041aef0(void)
{
    int local_c;
    int local_8;

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_00412a40();
        break;
    case 2:
        if (ui_mode == '\n') {
            local_8 = panel_controls[panel_control].value;
        }
        else {
            local_8 = page_controls[active_control].value;
        }
        if (local_8 > 0x64) {
            icon_bar_action();
        }
        else {
            if (page_choice_1 >= 10) {
                page_choice_1 = page_choice_1 - 10;
                if (page_choice_1 == 0) {
                    FUN_0044fe20(2, 1);
                }
                FUN_0041ac80(1, 1);
            }
            FUN_0044fe90(3, 1);
        }
        break;
    case 3:
        if (ui_mode == '\n') {
            local_c = panel_controls[panel_control].value;
        }
        else {
            local_c = page_controls[active_control].value;
        }
        if (local_c > 0x64) {
            icon_bar_action();
        }
        else {
            if (page_choice_1 < page_choice_2 - 10) {
                page_choice_1 = page_choice_1 + 10;
                if (page_choice_1 + 10 >= page_choice_2) {
                    FUN_0044fe20(3, 1);
                }
                FUN_0041ac80(1, 1);
            }
            FUN_0044fe90(2, 1);
        }
        break;
    default:
        icon_bar_action();
        break;
    }
}
