// MATCH: exact
// Oracle function at virtual address 0x00449c40.

#include "team.h"

extern int DAT_006973e0;
extern char DAT_00697439;
extern int DAT_0069c94c;
extern char page_choice_1[];
extern char DAT_006e5724[];
extern char DAT_006e5728[];
extern int panel_control;
extern short game_difficulty;
extern int close_panel();
extern int show_career_options_page();
extern int show_team_selection_panel();
extern int show_quick_start_page();
extern int show_scenarios_panel();
extern int FUN_00446ac0();
extern int show_link_play_panel();

void difficulty_panel_action(void)
{
    int local_4;

    switch (panel_control) {
    case 0:
        game_difficulty = *(int *)page_choice_1;
        teams[0].difficulty = *(char *)page_choice_1;
        switch (DAT_006973e0) {
        case 0:
            DAT_00697439 = 0;
            show_quick_start_page();
            break;
        case 1:
            show_team_selection_panel();
            break;
        case 2:
            show_scenarios_panel();
            break;
        case 3:
            DAT_0069c94c = *(int *)page_choice_1;
            show_link_play_panel();
            break;
        }
        return;
    case 1:
        close_panel(4);
        show_career_options_page();
        return;
    case 7:
        panel_control = *(int *)page_choice_1 + 2;
        panel_control++;
        if (panel_control > 6) {
            panel_control = 2;
        }
        difficulty_panel_action();
        return;
    default:
        local_4 = *(int *)page_choice_1;
        *(int *)page_choice_1 = panel_control - 2;
        if (*(int *)page_choice_1 != local_4) {
            FUN_00446ac0(*(int *)(DAT_006e5724 + (local_4 + 2 << 6)), *(int *)(DAT_006e5728 + (local_4 + 2 << 6)), 4, 0, 0x1cbb, local_4, 1);
            FUN_00446ac0(*(int *)(DAT_006e5724 + (*(int *)page_choice_1 + 2 << 6)), *(int *)(DAT_006e5728 + (*(int *)page_choice_1 + 2 << 6)), 4, 1, 0x1cbb, *(int *)page_choice_1, 1);
        }
        return;
    }
}
