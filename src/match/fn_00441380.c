// MATCH: exact
// Oracle function at virtual address 0x00441380.

#include "staff.h"

extern char chosen_value[];
extern int page_choice_2;
extern int page_choice_3;
extern int panel_control;
extern int close_panel();
extern int show_customise_engine_panel();
extern int draw_swap_team_row();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();

void swap_team_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int team;
        int person;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        switch (page_choice_2) {
        case 1:
            _f.person = find_designer(*(int *)chosen_value);
            designers[_f.person].team = designers[page_choice_3].team;
            designers[page_choice_3].team = *(char *)chosen_value;
            break;
        case 2:
            _f.person = find_engineer(*(int *)chosen_value);
            engineers[_f.person].team = engineers[page_choice_3].team;
            engineers[page_choice_3].team = *(char *)chosen_value;
            break;
        case 3:
            _f.person = find_mechanic(*(int *)chosen_value);
            mechanics[_f.person].team = mechanics[page_choice_3].team;
            mechanics[page_choice_3].team = *(char *)chosen_value;
            break;
        case 4:
            _f.person = find_commercial_manager(*(int *)chosen_value);
            commercial_managers[_f.person].team = commercial_managers[page_choice_3].team;
            commercial_managers[page_choice_3].team = *(char *)chosen_value;
            break;
        }
    case 1:
        close_panel(4);
        show_customise_engine_panel(page_choice_2);
        return;
    default:
        _f.team = *(int *)chosen_value;
        *(int *)chosen_value = panel_control - 2;
        if (_f.team != *(int *)chosen_value) {
            draw_swap_team_row(*(int *)chosen_value, 1);
            draw_swap_team_row(_f.team, 1);
        }
        return;
    }
}
