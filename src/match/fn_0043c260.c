// MATCH: exact
// Oracle function at virtual address 0x0043c260.

#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char ui_mode;
extern int panel_control;
extern char game_difficulty;
extern int active_control;
extern short _DAT_00716254;
int close_panel(unsigned char param_1);
int show_career_options_page(void);
int FUN_0043c0e0(int param_1, int param_2);
int FUN_0043c3a0(void);
int FUN_0043cc80(void);

void team_selection_panel_action(void)
{
    struct {
        int value;
        int old;
    } f;

    switch(panel_control) {
    case 0:
        close_panel(4);
        teams[0].control = 0;
        teams[page_choice_1].control = 1;
        _DAT_00716254 = 10;
        teams[page_choice_1].difficulty = game_difficulty;
        FUN_0043c3a0();
        FUN_0043cc80();
        break;
    case 1:
        close_panel(4);
        show_career_options_page();
        break;
    default:
        f.old = page_choice_1;
        if ((int)(char)ui_mode == 10) {
            f.value = panel_controls[panel_control].value;
        }
        else {
            f.value = page_controls[active_control].value;
        }
        page_choice_1 = f.value - 2;
        if (f.old != ((&page_choice_1)[0] + 0)) {
            FUN_0043c0e0(f.old, 1);
            FUN_0043c0e0(page_choice_1, 1);
        }
        break;
    }
}
