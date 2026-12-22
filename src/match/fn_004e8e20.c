// MATCH: exact
// Oracle function at virtual address 0x004e8e20.

extern short DAT_00645d02;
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
extern int FUN_0044fe20();
extern int FUN_0044fe90();
extern int icon_bar_action();
extern int FUN_00480000();
extern int FUN_004c3df0();
extern int FUN_004e8400();

void FUN_004e8e20(void)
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
        switch (DAT_00645d02) {
        case 0:
            FUN_004e8400();
            break;
        case 0xa:
            FUN_004c3df0();
            break;
        default:
            FUN_00480000(1);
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
                FUN_0044fe20(2, 0);
            }
        }
        else {
            page_choice_2 = 0x10;
            FUN_0044fe20(2, 0);
        }
        FUN_0044fe90(3, 0);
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
            FUN_0044fe90(2, 0);
            if (page_choice_2 == 0) {
                FUN_0044fe20(3, 0);
            }
        }
        show_page(0);
        return;
    default:
        icon_bar_action();
        return;
    }
}
