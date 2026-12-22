// MATCH: exact
// Oracle function at virtual address 0x00455f10.

#include "chassis.h"

extern int unused_0;
extern int dragged_gear;
extern int dragged_gear_ratio;
extern int network_mode;
extern int page_flags;
extern int page_event;
extern int page_choice_3;
extern int mouse_x;
extern short player_team;
extern char ui_mode;
extern int panel_flags;
extern int panel_event;
extern int page_choice_2;
extern int page_choice_1;
extern int active_control;
extern int draw_mechanics_bar();
extern int draw_gear_ratios();
extern int setup_item_changed();
extern int send_gear_ratios();
extern int take_mechanics_work();
extern int abs();

void drag_gear_ratio(void)
{
    int local_14_b;
    int p;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 0x3e7;
    local_4_l = mouse_x - 0x66;
    local_14_b = 0;
    p = 0;
    if (ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) {
        for (; chassis[page_choice_1][page_choice_2].gears - 1 > p; p++) {
            local_8 = abs(local_4_l - chassis[page_choice_1][page_choice_2].gear_ratio[p]);
            if (local_8 < local_c_g) {
                local_c_g = local_8;
                page_choice_3 = p;
            }
        }
        dragged_gear = page_choice_3;
        dragged_gear_ratio = chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3];
        goto LAB_00456044;
        active_control = 0x270f;
    }
LAB_00456044:
    ;
    if ((ui_mode == 0xa ? panel_event == 4 : page_event == 4) && chassis[page_choice_1][page_choice_2].gear_ratio[dragged_gear] != dragged_gear_ratio) {
        take_mechanics_work(player_team, 1);
        draw_mechanics_bar(0x56, 0x3a, 1);
        setup_item_changed(page_choice_1, page_choice_2, 1);
        if (network_mode != 0) {
            send_gear_ratios(page_choice_1, page_choice_2);
        }
    }
    if (page_choice_3 > 0 && chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 - 1] + 5 > local_4_l) {
        local_4_l = chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 - 1] + 5;
    }
    if (chassis[page_choice_1][page_choice_2].gears - 2 > page_choice_3 && chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 + 1] - 5 < local_4_l) {
        local_4_l = chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 + 1] - 5;
    }
    chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3] = local_4_l;
    draw_gear_ratios(1);
}
