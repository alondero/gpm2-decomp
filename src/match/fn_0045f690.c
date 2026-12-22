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
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        int text_4;
        int title_4;
        int text_5;
        int title_5;
        int count;
        int i;
        int local_14;
        int local_10;
        int local_c;
        int control;
        int team;
    } _f;
#pragma pack(pop)

    _f.control = panel_control;
    _f.local_c = page_choice_2;
    _f.local_14 = 0;
    close_panel(0);
    if (page_context == 6) {
        _f.team = player_team;
        _f.local_c = 2;
    }
    else {
        _f.team = page_choice_1;
    }
    if (_f.control != 0) {
        unsaved_changes = 1;
    }
    switch (_f.control) {
    case 0:
        FUN_00454370(1);
        break;
    case 1:
        _f.count = 0;
        _f.local_10 = _f.count;
        if (page_context == 6) {
            for (_f.i = 0; _f.i < 3; _f.i++) {
                _f.local_10++;
                if (FUN_0045fc30(page_choice_1, page_choice_2, _f.team, _f.i) != 0) {
                    _f.count++;
                }
            }
        }
        else {
            for (_f.i = 0; _f.i < 3; _f.i++) {
                if (_f.i != page_choice_2) {
                    _f.local_10++;
                    if (FUN_0045fc30(page_choice_1, page_choice_2, _f.team, _f.i) != 0) {
                        _f.count++;
                    }
                }
            }
        }
        if (_f.count == _f.local_10) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            _f.title_5 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            show_message(main_window, _f.text_5, _f.title_5, 0);
        }
        else {
            if (_f.count != 0) {
                LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
                _f.title_4 = (int)title_buffer;
                LoadStringA(app_instance, 0x3bb0, (int)text_buffer, 0xff);
                _f.text_4 = (int)text_buffer;
                show_message(main_window, _f.text_4, _f.title_4, 0);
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
            _f.i = 1;
            break;
        case 1:
            _f.i = 0;
            break;
        case 2:
            _f.i = 0;
            break;
        }
        if (FUN_0045fc30(page_choice_1, page_choice_2, _f.team, _f.i) != 0) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            _f.title_3 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            show_message(main_window, _f.text_3, _f.title_3, 0);
        }
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 3:
        switch (_f.local_c) {
        case 0:
            _f.i = 2;
            break;
        case 1:
            _f.i = 2;
            break;
        case 2:
            _f.i = 1;
            break;
        }
        if (FUN_0045fc30(page_choice_1, page_choice_2, _f.team, _f.i) != 0) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            _f.title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            show_message(main_window, _f.text_2, _f.title_2, 0);
        }
        _f.local_14 = 1;
        break;
    case 4:
        if (page_context == 6) {
            if (FUN_0045fc30(page_choice_1, page_choice_2, _f.team, 2) != 0) {
                LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
                _f.title = (int)title_buffer;
                LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                show_message(main_window, _f.text, _f.title, 0);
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
