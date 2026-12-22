// MATCH: exact
// Oracle function at virtual address 0x00462210.

#include "control.h"
#include "part.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069f16c[];
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char part_count[];
extern int active_control;
extern int advance_game();
extern int draw_team_bar();
extern int show_message();
extern int speed_up_control_repeat();
extern int release_control();
extern int icon_bar_action();
extern int leave_car_pages();
extern int show_manufacturing_page();
extern int draw_engineers_split();
extern int draw_engineers_free_time();
extern int engineers_free_time();
extern int draw_manufacturing_row();
extern int book_payment();
extern int money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void manufacturing_page_action(void)
{
    int title_m;
    int format_2;
    int the_text;
    int title;
    int text;
    int title_3;
    int control_value_5;
    int local_158;
    int local_16;
    int this_control_value;
    int this_amount;
    int local_9;
    int part_allocation_6;
    int local_13;
    int local_8;
    int line_share_2;
    int local_12;
    int control_a;
    char text_9[300];

    local_9 = active_control - 5;
    local_8 = local_9 % 3;
    if (ui_mode == 0xa) {
        this_control_value = panel_controls[panel_control].value;
    }
    else {
        this_control_value = page_controls[active_control].value;
    }
    local_12 = this_control_value + page_choice_1;
    part_allocation_6 = (int)(&teams[player_team].part_allocation[local_12]);
    line_share_2 = (int)(&teams[player_team].line_share[1]);
    local_13 = 0;
    this_amount = 0;
    control_a = active_control;
    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        leave_car_pages();
        return;
    case 2:
        if (page_choice_1 == 0) {
            page_choice_1 = 0xb;
            page_choice_2 = 7;
        }
        else {
            page_choice_1 = 0;
            page_choice_2 = 9;
        }
        show_manufacturing_page();
        return;
    case 3:
        if (*(short *)(line_share_2) > 0) {
            (*(short *)(line_share_2))--;
        }
        draw_engineers_split(1);
        return;
    case 4:
        if (*(short *)(line_share_2) < 0x64) {
            (*(short *)(line_share_2))++;
        }
        draw_engineers_split(1);
        return;
    default:
        if (ui_mode == 0xa) {
            control_value_5 = panel_controls[panel_control].value;
        }
        else {
            control_value_5 = page_controls[active_control].value;
        }
        if (control_value_5 >= 0x64) {
            icon_bar_action();
        }
        else {
            if (*(unsigned char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(part_count + local_12) - 1 + player_team * 0xe78) + local_12 * 0x10) == *(unsigned char *)(part_count + local_12) - 1) {
                release_control();
                active_control = 0x270f;
                LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
                title_3 = (int)title_buffer;
                LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
                text = (int)text_buffer;
                show_message(main_window, text, title_3, 0);
                return;
            }
            else {
                if (teams[player_team].part_stage[local_12] >= 0xa) {
                    release_control();
                    active_control = 0x270f;
                    LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
                    title = (int)title_buffer;
                    LoadStringA(app_instance, 0x23a6, (int)text_buffer, 0xff);
                    the_text = (int)text_buffer;
                    show_message(main_window, the_text, title, 0);
                    return;
                }
            }
            if (teams[player_team].part_facility_hired[local_12] == 1) {
                local_13 = 1;
            }
            else {
                if (local_12 <= 7) {
                    if (teams[player_team].facility_state[4] != 2) {
                        local_13 = 2;
                    }
                    else {
                        local_13 = 1;
                    }
                }
                else {
                    if (teams[player_team].facility_state[2] != 2) {
                        local_13 = 2;
                    }
                    else {
                        local_13 = 1;
                    }
                }
            }
            if (local_13 == 2) {
                this_amount = parts[(*(unsigned char *)(part_count + local_12) + (local_12 << 4)) - 1].cost * 2;
                if ((unsigned int)this_amount < 0x3e8) {
                    this_amount = 0x3e8;
                }
                LoadStringA(app_instance, 0x1d27, (int)text_buffer, 0xff);
                format_2 = (int)text_buffer;
                sprintf((int)text_9, format_2, money_text(this_amount));
                control_a = active_control;
                release_control();
                active_control = 0x270f;
                LoadStringA(app_instance, 0x1d28, (int)text_buffer, 0xff);
                title_m = (int)text_buffer;
                if (show_message(main_window, (int)text_9, title_m, 4) == 6) {
                    book_payment(player_team, 0xf, this_amount);
                    teams[player_team].part_facility_hired[local_12] = 1;
                    draw_team_bar(1);
                    active_control = control_a;
                    speed_up_control_repeat();
                }
                else {
                    local_13 = 0;
                    release_control();
                }
            }
            if (local_13 != 0) {
                unsaved_changes = 1;
                if (local_8 == 2) {
                    local_158 = (mouse_x - page_controls[active_control].left) - 0x19;
                    local_16 = engineers_free_time(player_team) + *(unsigned char *)(part_allocation_6);
                    local_158 = (local_16 < local_158 ? local_16 : local_158) > 0 ? (local_16 < local_158 ? local_16 : local_158) : 0;
                    if (local_16 - local_158 > 0) {
                        *(char *)(part_allocation_6) = (char)local_158;
                    }
                    else {
                        *(char *)(part_allocation_6) = (char)local_16;
                    }
                }
                else {
                    if (local_8 == 0 && engineers_free_time(player_team) > 0) {
                        (*(char *)(part_allocation_6))++;
                    }
                    else {
                        if (local_8 == 1 && *(unsigned char *)(part_allocation_6) > 0) {
                            (*(char *)(part_allocation_6))--;
                        }
                    }
                }
                draw_manufacturing_row(this_control_value, 1);
                draw_engineers_free_time(1);
                if (local_13 == 2) {
                    release_control();
                }
            }
        }
        return;
    }
}
