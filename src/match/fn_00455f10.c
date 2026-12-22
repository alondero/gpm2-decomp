// MATCH: exact
// Oracle function at virtual address 0x00455f10.

#include "chassis.h"

extern int unused_0;
extern int DAT_0053e17c;
extern int DAT_0053e180;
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
extern int FUN_004555a0();
extern int FUN_00455db0();
extern int FUN_0046edc0();
extern int FUN_0046f160();
extern int FUN_004c17b0();
extern int abs();

void FUN_00455f10(void)
{
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 0x3e7;
    local_4_l = mouse_x - 0x66;
    local_14_b = 0;
    local_10_f = 0;
    if (ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) {
        for (; chassis[page_choice_1][page_choice_2].gears - 1 > local_10_f; local_10_f++) {
            local_8 = abs(local_4_l - chassis[page_choice_1][page_choice_2].gear_ratio[local_10_f]);
            if (local_8 < local_c_g) {
                local_c_g = local_8;
                page_choice_3 = local_10_f;
            }
        }
        DAT_0053e17c = page_choice_3;
        DAT_0053e180 = chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3];
        goto LAB_00456044;
        active_control = 0x270f;
    }
LAB_00456044:
    ;
    if ((ui_mode == 0xa ? panel_event == 4 : page_event == 4) && chassis[page_choice_1][page_choice_2].gear_ratio[DAT_0053e17c] != DAT_0053e180) {
        FUN_004c17b0(player_team, 1);
        FUN_004555a0(0x56, 0x3a, 1);
        FUN_0046edc0(page_choice_1, page_choice_2, 1);
        if (network_mode != 0) {
            FUN_0046f160(page_choice_1, page_choice_2);
        }
    }
    if (page_choice_3 > 0 && chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 - 1] + 5 > local_4_l) {
        local_4_l = chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 - 1] + 5;
    }
    if (chassis[page_choice_1][page_choice_2].gears - 2 > page_choice_3 && chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 + 1] - 5 < local_4_l) {
        local_4_l = chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3 + 1] - 5;
    }
    chassis[page_choice_1][page_choice_2].gear_ratio[page_choice_3] = local_4_l;
    FUN_00455db0(1);
}
