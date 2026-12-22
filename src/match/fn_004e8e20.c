// MATCH: exact
// Oracle function at virtual address 0x004e8e20.

extern short page_context;
extern char DAT_00692f9c[];
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_006e574c[];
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
extern int FUN_004e8400();

void championship_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 0:
        if (team_bar_shown != 0) {
            advance_game(0);
        }
        return;
    case 1:
        switch (page_context) {
        case 0:
            FUN_004e8400();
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
            _f.local_4 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_4 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_4 > 0x64) {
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
            _f.local_8 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_8 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_8 > 0x64) {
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
