// MATCH: exact
// Oracle function at virtual address 0x004ded40.

#include "track.h"
#include "control.h"

extern int page_choice_1;
extern unsigned int page_choice_2;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int advance_game(char key);
int icon_bar_action(void);
int FUN_004a3d80(void);
int FUN_004d71a0();

void diary_page_action(void)
{
    int control_value;

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_004d71a0();
        break;
    default:
        if (ui_mode == '\n') {
            control_value = panel_controls[panel_control].value;
        }
        else {
            control_value = page_controls[active_control].value;
        }
        if (control_value >= 100) {
            icon_bar_action();
        }
        else {
            if (ui_mode == '\n') {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            page_choice_1 = 2;
            current_track = tracks[page_choice_2];
            FUN_004a3d80();
        }
        break;
    }
}
