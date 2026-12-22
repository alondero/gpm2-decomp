// MATCH: exact
// Oracle function at virtual address 0x0047f4a0.

#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int sponsors_time_opened;
extern int page_choice_1;
extern char unsaved_changes;
extern char sponsor_order[];
extern int mouse_x;
extern short player_team;
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int advance_game();
extern int show_main_page();
extern int icon_bar_action();
extern int open_sponsor_zones_page();
extern int show_merchandise_page();
extern int show_sponsors_time_page();
extern int draw_merchandising_time();
extern int draw_sponsors_free_time();
extern int sponsors_free_time();
extern int draw_sponsor_time();
extern int show_sponsor_contracts_page();
extern int show_advice_panel();

void sponsors_time_page_action(void)
{
    int control_value;
    int local_1c_a;
    int local_18_b;
    int row_a;
    unsigned char local_10_f;
    char local_c_g;
    int local_8;
    int local_4_l;

    sponsors_time_opened = 1;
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
        open_sponsor_zones_page();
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
        local_8 = (int)(&teams[player_team].merchandising_time);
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
        draw_merchandising_time(1);
        return;
    default:
        if (ui_mode == 0xa) {
            control_value = panel_controls[panel_control].value;
        }
        else {
            control_value = page_controls[active_control].value;
        }
        if (control_value >= 0x64) {
            icon_bar_action();
        }
        else {
            unsaved_changes = 1;
            local_4_l = (mouse_x - page_controls[active_control].left) - 0x19;
            row_a = (active_control - 0xa) / 3;
            local_18_b = *(int *)(sponsor_order + (page_choice_1 + row_a) * 4);
            local_8 = (int)(teams[player_team].sponsor_time[local_18_b]);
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
            local_10_f = sponsors_free_time(player_team) + *(unsigned char *)(local_8);
            local_1c_a = (local_10_f < local_1c_a ? local_10_f : local_1c_a) > 0 ? (local_10_f < local_1c_a ? local_10_f : local_1c_a) : 0;
            if (local_10_f - local_1c_a > 0) {
                *(char *)(local_8) = (char)local_1c_a;
            }
            else {
                *(char *)(local_8) = (char)local_10_f;
            }
            draw_sponsor_time(row_a, 1);
            draw_sponsors_free_time(1);
        }
        return;
    }
}
