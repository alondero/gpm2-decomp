// MATCH: exact
// Oracle function at virtual address 0x0045f690.

extern char draw_internals_page[];
extern char draw_externals_page[];
extern int network_mode;
extern short page_context;
extern int page_draw;
extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char DAT_007179f8[];
extern char DAT_007179fc[];
extern int close_panel();
extern int draw_team_bar();
extern int show_message();
extern int FUN_00454370();
extern int FUN_004555a0();
extern int FUN_0045fc30();
extern int FUN_0046d070();
extern int FUN_0046ec20();
extern int save_or_load();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void copy_plans_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = panel_control;
    _f.local_c = page_choice_2;
    _f.local_14 = 0;
    close_panel(0);
    if (page_context == 6) {
        _f.local_4 = player_team;
        _f.local_c = 2;
    }
    else {
        _f.local_4 = page_choice_1;
    }
    if (_f.local_8 != 0) {
        unsaved_changes = 1;
    }
    switch (_f.local_8) {
    case 0:
        FUN_00454370(1);
        break;
    case 1:
        _f.local_1c = 0;
        _f.local_10 = _f.local_1c;
        if (page_context == 6) {
            for (_f.local_18 = 0; _f.local_18 < 3; _f.local_18++) {
                _f.local_10++;
                if (FUN_0045fc30(page_choice_1, page_choice_2, _f.local_4, _f.local_18) != 0) {
                    _f.local_1c++;
                }
            }
        }
        else {
            for (_f.local_18 = 0; _f.local_18 < 3; _f.local_18++) {
                if (_f.local_18 != page_choice_2) {
                    _f.local_10++;
                    if (FUN_0045fc30(page_choice_1, page_choice_2, _f.local_4, _f.local_18) != 0) {
                        _f.local_1c++;
                    }
                }
            }
        }
        if (_f.local_1c == _f.local_10) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            _f.local_20 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            _f.local_24 = (int)text_buffer;
            show_message(main_window, _f.local_24, _f.local_20, 0);
        }
        else {
            if (_f.local_1c != 0) {
                LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
                _f.local_28 = (int)title_buffer;
                LoadStringA(app_instance, 0x3bb0, (int)text_buffer, 0xff);
                _f.local_2c = (int)text_buffer;
                show_message(main_window, _f.local_2c, _f.local_28, 0);
                goto LAB_0045f8ab;
            }
        }
    LAB_0045f8ab:
        ;
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 2:
        switch (_f.local_c) {
        case 0:
            _f.local_18 = 1;
            break;
        case 1:
            _f.local_18 = 0;
            break;
        case 2:
            _f.local_18 = 0;
            break;
        }
        if (FUN_0045fc30(page_choice_1, page_choice_2, _f.local_4, _f.local_18) != 0) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            _f.local_30 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            _f.local_34 = (int)text_buffer;
            show_message(main_window, _f.local_34, _f.local_30, 0);
        }
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 3:
        switch (_f.local_c) {
        case 0:
            _f.local_18 = 2;
            break;
        case 1:
            _f.local_18 = 2;
            break;
        case 2:
            _f.local_18 = 1;
            break;
        }
        if (FUN_0045fc30(page_choice_1, page_choice_2, _f.local_4, _f.local_18) != 0) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            _f.local_38 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            _f.local_3c = (int)text_buffer;
            show_message(main_window, _f.local_3c, _f.local_38, 0);
        }
        _f.local_14 = 1;
        break;
    case 4:
        if (page_context == 6) {
            if (FUN_0045fc30(page_choice_1, page_choice_2, _f.local_4, 2) != 0) {
                LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
                _f.local_40 = (int)title_buffer;
                LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
                _f.local_44 = (int)text_buffer;
                show_message(main_window, _f.local_44, _f.local_40, 0);
            }
        }
        else {
            save_or_load(0x100, (int)DAT_007179f8);
        }
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 5:
        if (save_or_load(0x200, (int)DAT_007179fc) != 0) {
            return;
        }
        else {
            if (network_mode != 0) {
                FUN_0046d070(0xfe, page_choice_1, page_choice_2);
            }
            _f.local_14 = 1;
        }
        break;
    }
    if (_f.local_14 != 0) {
        FUN_0046ec20();
    }
    else {
        if (page_draw == (int)draw_internals_page) {
            FUN_004555a0(0x56, 0x3a, 1);
        }
        else {
            if (page_draw == (int)draw_externals_page) {
                FUN_004555a0(0x56, 0x3a, 1);
            }
        }
        draw_team_bar(1);
    }
}
