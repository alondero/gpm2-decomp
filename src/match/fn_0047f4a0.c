// MATCH: exact
// Oracle function at virtual address 0x0047f4a0.

#include "team.h"

extern int DAT_0067dc3c;
extern char DAT_00692f74[];
extern char DAT_00692f9c[];
extern int page_choice_1;
extern char unsaved_changes;
extern char DAT_006b7430[];
extern int mouse_x;
extern short player_team;
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int advance_game();
extern int show_main_page();
extern int icon_bar_action();
extern int FUN_004793d0();
extern int show_merchandise_page();
extern int show_sponsors_time_page();
extern int FUN_0047f0a0();
extern int FUN_0047f1a0();
extern int FUN_0047f2a0();
extern int FUN_0047f320();
extern int show_sponsor_contracts_page();
extern int show_advice_panel();

void sponsors_time_page_action(void)
{
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    unsigned char local_10_f;
    char local_c_g;
    int local_8;
    int local_4_l;

    DAT_0067dc3c = 1;
    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        show_advice_panel(0x25);
        return;
    case 2:
        show_sponsor_contracts_page();
        return;
    case 3:
        FUN_004793d0();
        return;
    case 4:
        show_merchandise_page();
        return;
    case 5:
        show_main_page();
        return;
    case 7:
        page_choice_1 -= 0xa;
        show_sponsors_time_page();
        return;
    case 6:
        page_choice_1 += 0xa;
        show_sponsors_time_page();
        return;
    case 8:
    case 9:
        unsaved_changes = 1;
        local_8 = (int)(&teams[player_team].field_1ef);
        if (active_control == 8) {
            if (*(unsigned char *)(local_8) < 0x64) {
                (*(char *)(local_8))++;
            }
        }
        else {
            if (*(unsigned char *)(local_8) > 0) {
                (*(char *)(local_8))--;
            }
        }
        FUN_0047f0a0(1);
        return;
    default:
        if (ui_mode == 0xa) {
            local_20_b = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            local_20_b = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (local_20_b >= 0x64) {
            icon_bar_action();
        }
        else {
            unsaved_changes = 1;
            local_4_l = (mouse_x - *(int *)(DAT_00692f74 + (active_control << 6))) - 0x19;
            local_14_b = (active_control - 0xa) / 3;
            local_18_b = *(int *)(DAT_006b7430 + (page_choice_1 + local_14_b) * 4);
            local_8 = (int)(teams[player_team].field_100[local_18_b]);
            local_c_g = *(char *)(local_8);
            switch (active_control % 3) {
            case 1:
                if (*(unsigned char *)(local_8) < 0x64) {
                    local_1c_a = *(unsigned char *)(local_8) + 1;
                }
                else {
                    local_1c_a = 0x64;
                }
                break;
            case 2:
                if (*(unsigned char *)(local_8) > 0) {
                    local_1c_a = *(unsigned char *)(local_8) - 1;
                }
                else {
                    local_1c_a = 0;
                }
                break;
            case 0:
                local_1c_a = local_4_l;
                break;
            }
            local_10_f = FUN_0047f2a0(player_team) + *(unsigned char *)(local_8);
            local_1c_a = (local_10_f < local_1c_a ? local_10_f : local_1c_a) > 0 ? (local_10_f < local_1c_a ? local_10_f : local_1c_a) : 0;
            if (local_10_f - local_1c_a > 0) {
                *(char *)(local_8) = (char)local_1c_a;
            }
            else {
                *(char *)(local_8) = (char)local_10_f;
            }
            FUN_0047f320(local_14_b, 1);
            FUN_0047f1a0(1);
        }
        return;
    }
}
