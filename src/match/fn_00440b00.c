// MATCH: exact
// Oracle function at virtual address 0x00440b00.

#include "control.h"
#include "engine.h"
#include "staff.h"

extern int page_choice_2;
extern int page_choice_3;
extern char mechanic_names[];
extern char engine_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char manufacturer_names[];
extern int mouse_y;
extern char panel_text[];
extern char ui_mode;
extern int panel_control;
extern char DAT_00717160[];
extern int active_control;
extern int close_panel();
extern int shade_area();
extern int show_customise_game_panel();
extern int FUN_00440850();
extern int show_swap_team_panel();
extern int next_panel_text_field();
extern int save_or_load();
extern int strcpy();

void customise_engine_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int person;
        int local_c;
        int local_8;
        int ability;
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
            next_panel_text_field(2, 0x21);
        }
        else {
            next_panel_text_field(3, 0xf);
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
        if ((ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 1 || (ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 2) {
            _f.person = (panel_control - _f.local_8) / 2;
            switch (page_choice_2) {
            case 1:
                _f.ability = (int)(&designers[_f.person].ability);
                break;
            case 2:
                _f.ability = (int)(&engineers[_f.person].ability);
                break;
            case 3:
                _f.ability = (int)(&mechanics[_f.person].ability);
                break;
            case 4:
                _f.ability = (int)(&commercial_managers[_f.person].ability);
                break;
            case 5:
                _f.ability = (int)(&engines[_f.person].quality);
                break;
            }
            if ((ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 1 && *(unsigned char *)(_f.ability) > 0) {
                (*(char *)(_f.ability))--;
            }
            else {
                if ((ui_mode == 0xa ? panel_controls[panel_control].value : page_controls[active_control].value) == 2 && *(unsigned char *)(_f.ability) < 9) {
                    (*(char *)(_f.ability))++;
                }
            }
            _f.person <<= 1;
            _f.person += _f.local_8;
            shade_area(panel_controls[_f.person].left + 0x14, panel_controls[_f.person].top, 0x50, 0x14, 0x400);
            FUN_00440850((_f.person - _f.local_8) / 2, 1);
        }
        else {
            if (page_choice_2 == 5) {
                _f.person = panel_control - 2 >> 1;
                panel_control = _f.person * 2 + 2;
            }
            else {
                _f.person = panel_control - 3;
            }
            switch (page_choice_2) {
            case 1:
                strcpy((int)(designer_names + (char)designers[_f.person].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 2:
                strcpy((int)(engineer_names + (char)engineers[_f.person].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 3:
                strcpy((int)(mechanic_names + (char)mechanics[_f.person].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 4:
                strcpy((int)(commercial_manager_names + (char)commercial_managers[_f.person].id * 0x14), (int)(panel_text + panel_control * 0x32));
                break;
            case 5:
                strcpy((int)(engine_names + engines[_f.person].name * 0x14), (int)(panel_text + panel_control * 0x32));
                strcpy((int)(manufacturer_names + engines[_f.person].manufacturer * 0x14), (int)(panel_text + (panel_control + 1) * 0x32));
                break;
            }
        }
        return;
    }
}
