// MATCH: exact
// Oracle function at virtual address 0x00440b00.

#include "staff.h"

extern char DAT_00692f9c[];
extern int page_choice_2;
extern int page_choice_3;
extern char mechanic_names[];
extern char DAT_0069def0[];
extern char DAT_0069defd[];
extern char engine_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char manufacturer_names[];
extern int mouse_y;
extern char panel_text[];
extern char DAT_006e5724[];
extern char DAT_006e5728[];
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern char DAT_00717160[];
extern int active_control;
extern int close_panel();
extern int shade_area();
extern int show_customise_game_panel();
extern int FUN_00440850();
extern int show_swap_team_panel();
extern int FUN_0046f700();
extern int save_or_load();
extern int strcpy();

void customise_engine_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0x14;
    if (page_choice_2 == 5) {
        _f.local_8 = 0x22;
    }
    else {
        _f.local_8 = 0x10;
    }
    page_choice_3 = (mouse_y - 0x4e) / _f.local_c;
    switch (panel_control) {
    case -1:
        if (page_choice_2 == 5) {
            FUN_0046f700(2, 0x21);
        }
        else {
            FUN_0046f700(3, 0xf);
        }
        return;
    case 1:
        save_or_load(9, (int)DAT_00717160);
    case 0:
        close_panel(4);
        show_customise_game_panel();
        return;
    case 2:
        if (page_choice_2 != 5) {
            if (page_choice_3 < 0xd) {
                close_panel(4);
                show_swap_team_panel();
                return;
            }
            else {
                return;
            }
        }
    default:
        if ((ui_mode == 0xa ? *(int *)(DAT_006e574c + (panel_control << 6)) : *(int *)(DAT_00692f9c + (active_control << 6))) == 1 || (ui_mode == 0xa ? *(int *)(DAT_006e574c + (panel_control << 6)) : *(int *)(DAT_00692f9c + (active_control << 6))) == 2) {
            _f.local_10 = (panel_control - _f.local_8) / 2;
            switch (page_choice_2) {
            case 1:
                _f.local_4 = (int)(&designers[_f.local_10].ability);
                break;
            case 2:
                _f.local_4 = (int)(&engineers[_f.local_10].ability);
                break;
            case 3:
                _f.local_4 = (int)(&mechanics[_f.local_10].ability);
                break;
            case 4:
                _f.local_4 = (int)(&commercial_managers[_f.local_10].ability);
                break;
            case 5:
                _f.local_4 = (int)(DAT_0069def0 + (_f.local_10 << 5) + 0x11);
                break;
            }
            if ((ui_mode == 0xa ? *(int *)(DAT_006e574c + (panel_control << 6)) : *(int *)(DAT_00692f9c + (active_control << 6))) == 1 && *(unsigned char *)(_f.local_4) > 0) {
                (*(char *)(_f.local_4))--;
            }
            else {
                if ((ui_mode == 0xa ? *(int *)(DAT_006e574c + (panel_control << 6)) : *(int *)(DAT_00692f9c + (active_control << 6))) == 2 && *(unsigned char *)(_f.local_4) < 9) {
                    (*(char *)(_f.local_4))++;
                }
            }
            _f.local_10 <<= 1;
            _f.local_10 += _f.local_8;
            shade_area(*(int *)(DAT_006e5724 + (_f.local_10 << 6)) + 0x14, *(int *)(DAT_006e5728 + (_f.local_10 << 6)), 0x50, 0x14, 0x400);
            FUN_00440850((_f.local_10 - _f.local_8) / 2, 1);
        }
        else {
            if (page_choice_2 == 5) {
                _f.local_10 = panel_control - 2 >> 1;
                panel_control = _f.local_10 * 2 + 2;
            }
            else {
                _f.local_10 = panel_control - 3;
            }
            switch (page_choice_2) {
            case 1:
                strcpy((int)(designer_names + (char)designers[_f.local_10].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 2:
                strcpy((int)(engineer_names + (char)engineers[_f.local_10].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 3:
                strcpy((int)(mechanic_names + (char)mechanics[_f.local_10].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 4:
                strcpy((int)(commercial_manager_names + (char)commercial_managers[_f.local_10].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 5:
                strcpy((int)(engine_names + *(char *)(DAT_0069def0 + (_f.local_10 << 5)) * 0x14), (int)(panel_text + panel_control * 0x32));
                strcpy((int)(manufacturer_names + *(char *)(DAT_0069defd + (_f.local_10 << 5)) * 0x14), (int)(panel_text + (panel_control + 1) * 0x32));
                break;
            }
        }
        return;
    }
}
