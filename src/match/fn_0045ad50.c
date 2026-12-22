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
extern int network_player;
extern int network_mode;
extern short page_context;
extern int marked_part;
extern int page_flags;
extern int page_event;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char unsaved_changes;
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
extern int draw_shelf_part();
extern int draw_part_shelf_message();
extern int fit_part();
extern int send_race_action();
extern int send_car_action();

void part_shelf_panel_action(void)
{
    int local_4;
    int the_car;
    int this_place;
    int local_3;
    int local_1;
    int i;
    int local_2;

    if (ui_mode == 0xa) {
        local_1 = panel_controls[panel_control].value;
    }
    else {
        local_1 = page_controls[active_control].value;
    }
    switch (panel_control) {
    case 0:
        local_1 = marked_part;
        close_panel(0);
        local_1 = teams[page_choice_1].part_owned[page_choice_3][local_1];
        if (local_1 != 0x10 && parts[(page_choice_3 << 4) + local_1].cost >= 0) {
            if (fit_part(page_choice_1, page_choice_2, page_choice_3, local_1, 1) == 0) {
            }
            else {
                unsaved_changes = 1;
                fitted_part(page_choice_1, page_choice_2, page_choice_3, local_1, 1);
                if (network_mode != 0 && network_player != 0 && page_context == 5) {
                    the_car = page_choice_1 * 3 + page_choice_2;
                    send_race_action(0, the_car, 6, page_choice_3, local_1);
                }
                else {
                    if (network_mode != 0 && page_context == 0) {
                        the_car = page_choice_1 * 3 + page_choice_2;
                        send_car_action(0, the_car, 0xc9, page_choice_3, local_1);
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
        if (parts[(page_choice_3 << 4) + local_1].cost < 0) {
            return;
        }
        if (ui_mode == 0xa) {
            if (panel_event == 3) {
                local_2 = 1;
            }
            else {
                local_2 = 0;
            }
        }
        else {
            if (page_event == 3) {
                local_2 = 1;
            }
            else {
                local_2 = 0;
            }
        }
        if (local_2 != 0) {
            draw_part_shelf_message(0, 1);
        }
        else {
            if (ui_mode == 0xa) {
                if (panel_event == 1) {
                    local_3 = 1;
                }
                else {
                    local_3 = 0;
                }
            }
            else {
                if (page_event == 1) {
                    local_3 = 1;
                }
                else {
                    local_3 = 0;
                }
            }
            if (local_3 != 0) {
                draw_part_shelf_message(panel_control - 1, 1);
            }
            else {
                if (ui_mode == 0xa) {
                    local_4 = panel_flags & 1;
                }
                else {
                    local_4 = page_flags & 1;
                }
                if (local_4 != 0) {
                    draw_part_shelf_message(panel_control - 1, 1);
                    for (i = 0; i < 0x10; i++) {
                        if (teams[page_choice_1].part_owned[page_choice_3][i] == local_1) {
                            break;
                        }
                    }
                    if (marked_part != i) {
                        this_place = marked_part;
                        marked_part = -1;
                        draw_shelf_part(this_place);
                        marked_part = i;
                        draw_shelf_part(i);
                    }
                }
            }
        }
        return;
    }
}
