// MATCH: exact
// Oracle function at virtual address 0x004467f0.

#include "team.h"

extern unsigned char DAT_0069c8b8;
extern int panel_control;
extern char game_difficulty;
extern int close_panel();
extern int move_players_first();
extern int next_human_team();
extern int show_quick_start_page();
extern int draw_select_team_row();

void select_team_panel_action(void)
{
    int the_other_team;
    int the_team;

    switch (panel_control) {
    case 0:
        the_team = next_human_team(0);
        teams[the_team].control = 0;
        teams[DAT_0069c8b8].control = 1;
        teams[DAT_0069c8b8].difficulty = game_difficulty;
        move_players_first();
    case 1:
        close_panel(4);
        show_quick_start_page();
        return;
    default:
        the_other_team = DAT_0069c8b8;
        DAT_0069c8b8 = panel_control - 2;
        if (DAT_0069c8b8 != the_other_team) {
            draw_select_team_row(the_other_team, 1);
            draw_select_team_row(DAT_0069c8b8, 1);
        }
        return;
    }
}
