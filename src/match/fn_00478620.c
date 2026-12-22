// MATCH: exact
// Oracle function at virtual address 0x00478620.

#include "control.h"

extern int page_choice_2;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int advance_game(char param_1);
int show_main_page(void);
int icon_bar_action(void);
int show_staff_time_panel(int param_1);
int show_research_project_page(void);

void research_projects_page_action(void)
{
    int local_8;

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        show_main_page();
        break;
    case 2:
        show_staff_time_panel(0);
        break;
    case 3:
        show_staff_time_panel(2);
        break;
    case 4:
        show_staff_time_panel(1);
        break;
    default:
        if (ui_mode == '\n') {
            local_8 = panel_controls[panel_control].value;
        }
        else {
            local_8 = page_controls[active_control].value;
        }
        if (local_8 >= 100) {
            icon_bar_action();
        }
        else {
            page_choice_2 = active_control - 5;
            show_research_project_page();
        }
        break;
    }
}
