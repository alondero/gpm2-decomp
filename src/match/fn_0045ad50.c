// MATCH: exact
// Oracle function at virtual address 0x0045ad50.

#include "control.h"
#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_0;
extern int network_player;
extern int network_mode;
extern short page_context;
extern int DAT_006909e0;
extern int page_flags;
extern char DAT_00692f9c[];
extern int page_event;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069f16c[];
extern char unsaved_changes;
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern int close_panel();
extern int draw_team_bar();
extern int load_external_part_pictures();
extern int load_internal_part_pictures();
extern int redraw_internal_part();
extern int redraw_external_part();
extern int show_pick_internal_part_panel();
extern int fitted_part();
extern int draw_chassis_weight();
extern int FUN_0045aa80();
extern int draw_part_shelf_message();
extern int fit_part();
extern int send_race_action();
extern int send_car_action();

void part_shelf_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int car;
        int local_c;
        int i;
        int local_4;
    } _f;
#pragma pack(pop)

    if (ui_mode == 0xa) {
        _f.local_c = panel_controls[panel_control].value;
    }
    else {
        _f.local_c = page_controls[active_control].value;
    }
    switch (panel_control) {
    case 0:
        _f.local_c = DAT_006909e0;
        close_panel(0);
        _f.local_c = ((unsigned char (*)[16])(DAT_0069f16c + page_choice_1 * 0xe78 + _f.local_c))[page_choice_3][0];
        if (_f.local_c != 0x10 && parts[(page_choice_3 << 4) + _f.local_c].cost >= 0) {
            if (fit_part(page_choice_1, page_choice_2, page_choice_3, _f.local_c, 1) == 0) {
            }
            else {
                unsaved_changes = 1;
                fitted_part(page_choice_1, page_choice_2, page_choice_3, _f.local_c, 1);
                if (network_mode != 0 && network_player != 0 && page_context == 5) {
                    _f.car = page_choice_1 * 3 + page_choice_2;
                    send_race_action(0, _f.car, 6, page_choice_3, _f.local_c);
                }
                else {
                    if (network_mode != 0 && page_context == 0) {
                        _f.car = page_choice_1 * 3 + page_choice_2;
                        send_car_action(0, _f.car, 0xc9, page_choice_3, _f.local_c);
                    }
                }
            }
            if (page_choice_3 >= 0xb) {
                load_external_part_pictures();
                redraw_external_part(page_choice_3 - 0xb, 1);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
            }
            else {
                load_internal_part_pictures();
                redraw_internal_part(page_choice_3, 1);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
            }
            draw_team_bar(1);
        }
        return;
    case 1:
        close_panel(0);
        return;
    case 2:
        close_panel(4);
        show_pick_internal_part_panel(page_choice_3);
        return;
    default:
        if (parts[(page_choice_3 << 4) + _f.local_c].cost < 0) {
            return;
        }
        if (ui_mode == 0xa) {
            if (panel_event == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        else {
            if (page_event == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        if (_f.local_14 != 0) {
            draw_part_shelf_message(0, 1);
        }
        else {
            if (ui_mode == 0xa) {
                if (panel_event == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            else {
                if (page_event == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            if (_f.local_18 != 0) {
                draw_part_shelf_message(panel_control - 1, 1);
            }
            else {
                if (ui_mode == 0xa) {
                    _f.local_1c = panel_flags & 1;
                }
                else {
                    _f.local_1c = page_flags & 1;
                }
                if (_f.local_1c != 0) {
                    draw_part_shelf_message(panel_control - 1, 1);
                    for (_f.i = 0; _f.i < 0x10; _f.i++) {
                        if (*(unsigned char *)(DAT_0069f16c + page_choice_1 * 0xe78 + _f.i + page_choice_3 * 0x10) == _f.local_c) {
                            break;
                        }
                    }
                    if (((&DAT_006909e0)[0] + 0) != _f.i) {
                        _f.local_4 = DAT_006909e0;
                        DAT_006909e0 = -1;
                        FUN_0045aa80(_f.local_4);
                        DAT_006909e0 = _f.i;
                        FUN_0045aa80(_f.i);
                    }
                }
            }
        }
        return;
    }
}
