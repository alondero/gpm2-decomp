// MATCH: exact
// Oracle function at virtual address 0x00459890.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "chassis.h"

extern int unused_0;
extern int network_mode;
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int icon_bar_action(void);
int leave_car_pages();
int draw_driver_aid(unsigned int line, int redraw);
unsigned int choose_next_seat(int seat);
int chassis_parts_score(int team, int seat);
int draw_chassis_weight(unsigned int team, int seat, int x, int y, int redraw);
int show_other_car_designs_panel(void);
int show_copy_plans_panel(void);
int open_acquire_part_panel(char kind);
int offer_new_chassis(int team, int seat);
int return_to_car_report();
int show_research_menu_page(void);
int start_session(int session);
int aid_wears_out(int line);
int open_pit_stops_page(int team, int seat, int context);
int send_race_action(int must_be_kept, int car, int action, int param_4, int param_5);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);

void driver_aids_page_action(void)
{
    unsigned int control_value_8;
    int control_value_7;
    unsigned int control_value_6;
    char *this_text2;
    char *caption2_8;
    int control_value_4;
    char *this_text;
    char *caption_4;
    int row_4;
    int the_driver_aids;
    int seat_index;

    seat_index = 0;
    the_driver_aids = 0;
    switch(active_control) {
    case 0:
        if ((page_context != 5) && (page_context != 7)) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 6) {
            open_acquire_part_panel(2);
        }
        else {
            show_other_car_designs_panel();
        }
        return;
    case 2:
        if (page_context == 6) {
            open_acquire_part_panel(1);
        }
        else if (player_team == page_choice_1) {
            if (offer_new_chassis(page_choice_1, page_choice_2) != 0) {
                show_copy_plans_panel();
            }
            else {
            }
        }
        else {
            LoadStringA(app_instance, 0x1a1e, &title_buffer, 0xff);
            caption_4 = &title_buffer;
            LoadStringA(app_instance, 0x1a1d, &text_buffer, 0xff);
            this_text = &text_buffer;
            show_message(main_window, this_text, caption_4, 0);
        }
        break;
    case 3:
        if (page_context == 0) {
            leave_car_pages();
        }
        else if (page_context == 5) {
            send_race_action(0, page_choice_1 * 3 + page_choice_2, 9,
                chassis[page_choice_1][page_choice_2].driver_aids, 0);
            open_pit_stops_page((int)player_team, page_choice_2, 0);
        }
        else if (page_context == 6) {
            show_research_menu_page();
        }
        else if (page_context == 7) {
            return_to_car_report();
        }
        else {
            start_session((int)page_context);
        }
        break;
    case 4:
        seat_index = choose_next_seat(page_choice_2);
        break;
    default:
        if (ui_mode == '\n') {
            control_value_4 = panel_controls[panel_control].value;
        }
        else {
            control_value_4 = page_controls[active_control].value;
        }
        if (control_value_4 >= 100) {
            icon_bar_action();
            return;
        }
        else {
            if (player_team != page_choice_1) {
                LoadStringA(app_instance, 0x19d7, &title_buffer, 0xff);
                caption2_8 = &title_buffer;
                LoadStringA(app_instance, 0x1a04, &text_buffer, 0xff);
                this_text2 = &text_buffer;
                show_message(main_window, this_text2, caption2_8, 0);
            }
            else {
                if (offer_new_chassis(page_choice_1, page_choice_2) != 0) {
                    unsaved_changes = 1;
                    if (ui_mode == '\n') {
                        control_value_6 = panel_controls[panel_control].value;
                    }
                    else {
                        control_value_6 = page_controls[active_control].value;
                    }
                    if (aid_wears_out(control_value_6) != 0) {
                        chassis[page_choice_1][page_choice_2].laps_used[6] = 0;
                    }
                    if (ui_mode == '\n') {
                        control_value_7 = panel_controls[panel_control].value;
                    }
                    else {
                        control_value_7 = page_controls[active_control].value;
                    }
                    chassis[page_choice_1][page_choice_2].driver_aids =
                        chassis[page_choice_1][page_choice_2].driver_aids ^
                        (1 << control_value_7);
                    chassis[page_choice_1][page_choice_2].weight =
                        chassis_parts_score(page_choice_1, page_choice_2);
                    if (ui_mode == '\n') {
                        control_value_8 = panel_controls[panel_control].value;
                    }
                    else {
                        control_value_8 = page_controls[active_control].value;
                    }
                    draw_driver_aid(control_value_8, 1);
                    draw_chassis_weight(page_choice_1, page_choice_2, 0xf, 0x31, 1);
                }
                if ((network_mode != 0) && (page_context == 0)) {
                    row_4 = page_choice_1 * 3 + page_choice_2;
                    the_driver_aids = chassis[page_choice_1][page_choice_2].driver_aids;
                    send_car_action(0, row_4, 0xca, the_driver_aids, 0);
                }
            }
        }
        break;
    }
    if (seat_index == 1) {
        show_page(0);
    }
}
