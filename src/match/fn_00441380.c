// MATCH: exact
// Oracle function at virtual address 0x00441380.

#include "staff.h"

extern char DAT_00697430[];
extern int page_choice_2;
extern int page_choice_3;
extern int panel_control;
extern int close_panel();
extern int show_customise_engine_panel();
extern int FUN_00441290();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();

void swap_team_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        switch (page_choice_2) {
        case 1:
            _f.local_4 = find_designer(*(int *)DAT_00697430);
            designers[_f.local_4].team = designers[page_choice_3].team;
            designers[page_choice_3].team = *(char *)DAT_00697430;
            break;
        case 2:
            _f.local_4 = find_engineer(*(int *)DAT_00697430);
            engineers[_f.local_4].team = engineers[page_choice_3].team;
            engineers[page_choice_3].team = *(char *)DAT_00697430;
            break;
        case 3:
            _f.local_4 = find_mechanic(*(int *)DAT_00697430);
            mechanics[_f.local_4].team = mechanics[page_choice_3].team;
            mechanics[page_choice_3].team = *(char *)DAT_00697430;
            break;
        case 4:
            _f.local_4 = find_commercial_manager(*(int *)DAT_00697430);
            commercial_managers[_f.local_4].team = commercial_managers[page_choice_3].team;
            commercial_managers[page_choice_3].team = *(char *)DAT_00697430;
            break;
        }
    case 1:
        close_panel(4);
        show_customise_engine_panel(page_choice_2);
        return;
    default:
        _f.local_8 = *(int *)DAT_00697430;
        *(int *)DAT_00697430 = panel_control - 2;
        if (_f.local_8 != *(int *)DAT_00697430) {
            FUN_00441290(*(int *)DAT_00697430, 1);
            FUN_00441290(_f.local_8, 1);
        }
        return;
    }
}
