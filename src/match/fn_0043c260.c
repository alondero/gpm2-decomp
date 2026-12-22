// MATCH: exact
// Oracle function at virtual address 0x0043c260.

#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int page_choice_1;
extern char ui_mode;
extern int panel_control;
extern char game_difficulty;
extern int active_control;
extern short career_length;
int close_panel(unsigned char flags);
int show_career_options_page(void);
int draw_team_selection_row(int row, int redraw);
int set_up_new_game(void);
int restart_teams_panel(void);

void team_selection_panel_action(void)
{
    int the_old;
    int the_value;

    switch(panel_control) {
    case 0:
        close_panel(4);
        teams[0].control = 0;
        teams[page_choice_1].control = 1;
        career_length = 10;
        teams[page_choice_1].difficulty = game_difficulty;
        set_up_new_game();
        restart_teams_panel();
        break;
    case 1:
        close_panel(4);
        show_career_options_page();
        break;
    default:
        the_old = page_choice_1;
        if ((int)(char)ui_mode == 10) {
            the_value = panel_controls[panel_control].value;
        }
        else {
            the_value = page_controls[active_control].value;
        }
        page_choice_1 = the_value - 2;
        if (the_old != page_choice_1) {
            draw_team_selection_row(the_old, 1);
            draw_team_selection_row(page_choice_1, 1);
        }
        break;
    }
}
