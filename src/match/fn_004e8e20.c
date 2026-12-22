// MATCH: exact
// Oracle function at virtual address 0x004e8e20.

#include "control.h"

extern short page_context;
extern int page_choice_2;
extern int page_choice_3;
extern char ui_mode;
extern int panel_control;
extern int team_bar_shown;
extern int active_control;
extern int advance_game();
extern int show_page();
extern int dim_control();
extern int undim_control();
extern int icon_bar_action();
extern int start_session();
extern int next_event();
extern int leave_results_pages();

void championship_page_action(void)
{
    int control_value_2;
    int the_control_value;

    switch (active_control) {
    case 0:
        if (team_bar_shown != 0) {
            advance_game(0);
        }
        return;
    case 1:
        switch (page_context) {
        case 0:
            leave_results_pages();
            break;
        case 0xa:
            next_event();
            break;
        default:
            start_session(1);
            break;
        }
        return;
    case 2:
        if (ui_mode == 0xa) {
            control_value_2 = panel_controls[panel_control].value;
        }
        else {
            control_value_2 = page_controls[active_control].value;
        }
        if (control_value_2 > 0x64) {
            icon_bar_action();
            return;
        }
        if (page_choice_3 != 0) {
            page_choice_2 += 0x10;
            if (page_choice_2 + 0x10 >= page_choice_3) {
                dim_control(2, 0);
            }
        }
        else {
            page_choice_2 = 0x10;
            dim_control(2, 0);
        }
        undim_control(3, 0);
        show_page(0);
        return;
    case 3:
        if (ui_mode == 0xa) {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        if (the_control_value > 0x64) {
            icon_bar_action();
            return;
        }
        if ((page_choice_2 -= 0x10) == 0 || (page_choice_3 != 0 && page_choice_2 - 0x10 == 0)) {
            undim_control(2, 0);
            if (page_choice_2 == 0) {
                dim_control(3, 0);
            }
        }
        show_page(0);
        return;
    default:
        icon_bar_action();
        return;
    }
}
