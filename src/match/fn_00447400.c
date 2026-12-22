// MATCH: exact
// Oracle function at virtual address 0x00447400.

#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_2;
extern int page_choice_3;
extern char ui_mode;
extern int scratch_buffer;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int FUN_0043cc80();
extern int FUN_00443f30();
extern int FUN_00447270();
extern int FUN_00447300();
extern int shade_control();
extern int enable_control();
extern int restore_control_area();

void car_colours_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int control_value;
        int local_18;
        int local_14;
        int control_value_2;
        int team;
        int livery;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.team = 0;
    _f.local_4 = scratch_buffer;
    switch (panel_control) {
    case 1:
        for (; _f.team < 0xd; _f.team++) {
            teams[_f.team].livery = *(char *)(_f.local_4);
            _f.local_4 += 4;
        }
    case 0:
        close_panel(4);
        if (page_context == 1) {
            FUN_00443f30();
        }
        else {
            if (page_context == 2) {
                FUN_0043cc80();
            }
        }
        return;
    case 2:
        _f.livery = page_choice_2;
        page_choice_2 = -1;
        if (ui_mode == 0xa) {
            _f.control_value_2 = panel_controls[panel_control].value;
        }
        else {
            _f.control_value_2 = page_controls[active_control].value;
        }
        FUN_00447300(_f.control_value_2, 1);
        FUN_00447300(_f.livery, 1);
        page_choice_3 = 0;
        FUN_00447270(1);
        shade_control(2, 0);
        restore_control_area(2, 1);
        return;
    default:
        if (page_choice_3 == 0) {
            _f.livery = page_choice_2;
            if (ui_mode == 0xa) {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            FUN_00447300(_f.livery, 1);
            FUN_00447300(page_choice_2, 1);
            page_choice_3 = 1;
            FUN_00447270(1);
            enable_control(2, 1);
        }
        else {
            _f.livery = teams[page_choice_2].livery;
            if (ui_mode == 0xa) {
                _f.local_14 = panel_controls[panel_control].value;
            }
            else {
                _f.local_14 = page_controls[active_control].value;
            }
            teams[page_choice_2].livery = teams[_f.local_14].livery;
            if (ui_mode == 0xa) {
                _f.local_18 = panel_controls[panel_control].value;
            }
            else {
                _f.local_18 = page_controls[active_control].value;
            }
            teams[_f.local_18].livery = (char)_f.livery;
            _f.livery = page_choice_2;
            page_choice_2 = -1;
            if (ui_mode == 0xa) {
                _f.control_value = panel_controls[panel_control].value;
            }
            else {
                _f.control_value = page_controls[active_control].value;
            }
            FUN_00447300(_f.control_value, 1);
            FUN_00447300(_f.livery, 1);
            page_choice_3 = 0;
            FUN_00447270(1);
            shade_control(2, 0);
            restore_control_area(2, 1);
        }
        return;
    }
}
