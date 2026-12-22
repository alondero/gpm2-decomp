// MATCH: exact
// Oracle function at virtual address 0x004193c0.

#include "control.h"

extern int page_choice_3;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(unsigned char param_1);
int FUN_00417370(unsigned char param_1);
int FUN_004174c0(unsigned char param_1);

void choose_seat_panel_action(void)
{
    switch (panel_control) {
    default:
        if (ui_mode == 10) {
            page_choice_3 = panel_controls[panel_control].value;
        }
        else {
            page_choice_3 = page_controls[active_control].value;
        }
    case 0:
        close_panel(0);
        FUN_00417370(0);
        FUN_004174c0(0);
        break;
    }
}
