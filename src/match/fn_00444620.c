// MATCH: exact
// Oracle function at virtual address 0x00444620.

extern short page_context;
extern char DAT_00692f9c[];
extern char DAT_00697439;
extern int page_choice_1;
extern int page_choice_2;
extern char team_names[];
extern char DAT_0069eb30[];
extern char DAT_0069eb31[];
extern int mouse_y;
extern char panel_text[];
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern char DAT_00717248[];
extern int active_control;
extern char manager_names[];
extern int close_panel();
extern int show_main_page();
extern int FUN_00430b50();
extern int FUN_0043c3a0();
extern int FUN_0043cca0();
extern int show_customise_game_panel();
extern int show_team_logo_panel();
extern int show_choose_engine_panel();
extern int show_choose_circuit_page();
extern int FUN_00444910();
extern int show_car_colours_panel();
extern int show_time_control_panel();
extern int FUN_0046f700();
extern int save_or_load();
extern int strcpy();

void customise_teams_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (mouse_y - 0x57) / 0x12;
    _f.local_8 = _f.local_4 * 0x12 + 0x57;
    page_choice_2 = 1;
    switch (panel_control) {
    case -1:
        FUN_0046f700(5, 0x1e);
        return;
    case 0:
        close_panel(4);
        FUN_00444910();
        show_customise_game_panel();
        return;
    case 1:
        if (_f.local_4 < 0xd) {
            close_panel(4);
            page_choice_1 = _f.local_4;
            show_team_logo_panel();
        }
        return;
    case 2:
        if (_f.local_4 < 0xd) {
            FUN_0043cca0(_f.local_8, _f.local_4);
        }
        return;
    case 3:
        if (_f.local_4 < 0xd) {
            close_panel(4);
            page_choice_1 = _f.local_4;
            show_choose_engine_panel();
        }
        return;
    case 4:
        if (_f.local_4 < 0xd) {
            close_panel(4);
            page_choice_1 = _f.local_4;
            page_context = 0;
            show_choose_circuit_page();
        }
        return;
    case 0x1f:
        if (ui_mode == 0xa) {
            _f.local_c = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_c = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_c == 1) {
            close_panel(4);
            page_context = 1;
            show_car_colours_panel();
        }
        else {
            close_panel(4);
            FUN_00444910();
            FUN_0043c3a0();
            FUN_00430b50();
            if (show_time_control_panel() == 0) {
                show_main_page();
            }
            DAT_00697439 = 0;
        }
        return;
    case 0x20:
        save_or_load(0x10, (int)DAT_00717248);
        return;
    case 0x21:
        close_panel(4);
        page_context = 2;
        show_car_colours_panel();
        return;
    default:
        _f.local_8 = panel_control - 1 | 1;
        strcpy((int)(team_names + *(unsigned char *)(DAT_0069eb30 + (_f.local_8 - 5 >> 1) * 0xe78) * 0x14), (int)(panel_text + _f.local_8 * 0x32));
        strcpy(*(int *)(manager_names + *(unsigned char *)(DAT_0069eb31 + (_f.local_8 - 5 >> 1) * 0xe78) * 4), (int)(panel_text + (_f.local_8 + 1) * 0x32));
        return;
    }
}
