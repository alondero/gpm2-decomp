// MATCH: exact
// Oracle function at virtual address 0x0044b680.

extern int DAT_0054e6c0;
extern int network_players;
extern int DAT_00589fc4;
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int panel_y;
extern char DAT_006e5724[];
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int show_career_options_page();
extern int FUN_00446ac0();
extern int show_link_play_panel();
extern int FUN_0044b490();
extern int FUN_0044b5d0();
extern int show_link_team_selection_panel();
extern int FUN_004fce80();
extern int FUN_005030d0();
extern int FUN_00503700();
extern int FUN_00504470();
extern int FUN_00504ca0();
extern int FUN_005050f0();
extern int FUN_00533ff0();

void FUN_0044b680(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (panel_control < 3) {
        if (page_choice_1 == 1) {
            switch (panel_control) {
            case 0:
                close_panel(4);
                show_career_options_page();
                return;
            case 1:
            case 2:
                DAT_00589fc4 = 0;
                DAT_0054e6c0 = 1;
                if (FUN_005030d0(panel_control == 2 ? 1 : 0) != 0) {
                    close_panel(4);
                    network_players = 2;
                    show_link_team_selection_panel();
                }
                else {
                    close_panel(4);
                    show_link_play_panel();
                }
                return;
            }
        }
        else {
            if (panel_control == 1) {
                close_panel(4);
                show_career_options_page();
                return;
            }
        }
    }
    if (ui_mode == 0xa) {
        _f.local_8 = *(int *)(DAT_006e574c + (panel_control << 6));
    }
    else {
        _f.local_8 = *(int *)(DAT_00692f9c + (active_control << 6));
    }
    if (_f.local_8 == 0xa) {
        if (page_choice_1 == 1) {
            panel_control = 4;
        }
        else {
            panel_control = 3;
        }
        FUN_0044b680();
        return;
    }
    else {
        if (ui_mode == 0xa) {
            _f.local_c = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_c = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_c == 0xb) {
            panel_control = 0;
            FUN_0044b680();
        }
    }
    switch (panel_control) {
    case 0:
        DAT_00589fc4 = 0;
        switch (page_choice_1) {
        case 1:
            DAT_0054e6c0 = 1;
            if (FUN_005030d0(0) != 0) {
                network_players = 2;
                show_link_team_selection_panel();
            }
            else {
                show_link_play_panel();
            }
            break;
        case 2:
            DAT_0054e6c0 = 2;
            FUN_004fce80();
            _f.local_4 = FUN_00533ff0();
            switch (_f.local_4) {
            case 3:
                FUN_00504ca0();
                show_career_options_page();
                break;
            case 0:
                FUN_00504ca0();
                break;
            case 1:
            case 2:
                FUN_005050f0();
                FUN_00504470(_f.local_4);
                break;
            }
            switch (_f.local_4) {
            case 1:
            case 3:
                break;
            case 2:
                break;
            default:
                close_panel(4);
                show_link_play_panel();
                break;
            }
            goto LAB_0044b97b;
            close_panel(4);
            show_link_play_panel();
        LAB_0044b97b:
            ;
            break;
        }
        return;
    case 1:
        close_panel(4);
        show_career_options_page();
        return;
    case 3:
    case 4:
        if (panel_control - 2 != page_choice_1) {
            _f.local_4 = page_choice_1;
            page_choice_1 = panel_control - 2;
            FUN_00446ac0(*(int *)(DAT_006e5724 + (_f.local_4 + 2 << 6)), (_f.local_4 - 1) * 0x1e + panel_y + 0x20, 3, 0, 0x3a9a, _f.local_4 - 1, 1);
            FUN_00446ac0(*(int *)(DAT_006e5724 + (page_choice_1 + 2 << 6)), (page_choice_1 - 1) * 0x1e + panel_y + 0x20, 3, 1, 0x3a9a, page_choice_1 - 1, 1);
            FUN_0044b5d0(1);
            FUN_0044b490(1);
        }
        return;
    case 5:
        FUN_00503700(page_choice_1);
        return;
    }
}
