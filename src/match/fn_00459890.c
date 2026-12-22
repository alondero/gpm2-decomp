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
int FUN_00453950();
int FUN_00459650(unsigned int line, int redraw);
unsigned int FUN_00459df0(int seat);
int chassis_parts_score(int team, int seat);
int draw_chassis_weight(unsigned int team, int seat, int x, int y, int redraw);
int show_other_car_designs_panel(void);
int show_copy_plans_panel(void);
int FUN_00462e60(char param_1);
int FUN_004655a0(int team, int seat);
int FUN_00467da0();
int show_research_menu_page(void);
int start_session(int session);
int FUN_0049d370(int line);
int FUN_005135d0(int team, int seat, int a3);
int send_race_action(int param_1, int car, int action, int param_4, int param_5);
int send_car_action(int param_1, int car, int action, unsigned int param_4, unsigned int param_5);

void driver_aids_page_action(void)
{
#pragma pack(push, 1)
    struct {
        unsigned int control_value;
        int control_value_2;
        unsigned int control_value_3;
        char * text2;
        char * caption2;
        int control_value_4;
        char * text;
        char * caption;
        int row;
        int driver_aids;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.driver_aids = 0;
    switch(active_control) {
    case 0:
        if ((page_context != 5) && (page_context != 7)) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 6) {
            FUN_00462e60(2);
        }
        else {
            show_other_car_designs_panel();
        }
        return;
    case 2:
        if (page_context == 6) {
            FUN_00462e60(1);
        }
        else if (player_team == page_choice_1) {
            if (FUN_004655a0(page_choice_1, page_choice_2) != 0) {
                show_copy_plans_panel();
            }
            else {
            }
        }
        else {
            LoadStringA(app_instance, 0x1a1e, &title_buffer, 0xff);
            _f.caption = &title_buffer;
            LoadStringA(app_instance, 0x1a1d, &text_buffer, 0xff);
            _f.text = &text_buffer;
            show_message(main_window, _f.text, _f.caption, 0);
        }
        break;
    case 3:
        if (page_context == 0) {
            FUN_00453950();
        }
        else if (page_context == 5) {
            send_race_action(0, page_choice_1 * 3 + page_choice_2, 9,
                chassis[page_choice_1][page_choice_2].driver_aids, 0);
            FUN_005135d0((int)player_team, page_choice_2, 0);
        }
        else if (page_context == 6) {
            show_research_menu_page();
        }
        else if (page_context == 7) {
            FUN_00467da0();
        }
        else {
            start_session((int)page_context);
        }
        break;
    case 4:
        _f.local_8 = FUN_00459df0(page_choice_2);
        break;
    default:
        if (ui_mode == '\n') {
            _f.control_value_4 = panel_controls[panel_control].value;
        }
        else {
            _f.control_value_4 = page_controls[active_control].value;
        }
        if (_f.control_value_4 >= 100) {
            icon_bar_action();
            return;
        }
        else {
            if (player_team != page_choice_1) {
                LoadStringA(app_instance, 0x19d7, &title_buffer, 0xff);
                _f.caption2 = &title_buffer;
                LoadStringA(app_instance, 0x1a04, &text_buffer, 0xff);
                _f.text2 = &text_buffer;
                show_message(main_window, _f.text2, _f.caption2, 0);
            }
            else {
                if (FUN_004655a0(page_choice_1, page_choice_2) != 0) {
                    unsaved_changes = 1;
                    if (ui_mode == '\n') {
                        _f.control_value_3 = panel_controls[panel_control].value;
                    }
                    else {
                        _f.control_value_3 = page_controls[active_control].value;
                    }
                    if (FUN_0049d370(_f.control_value_3) != 0) {
                        chassis[page_choice_1][page_choice_2].field_56[6] = 0;
                    }
                    if (ui_mode == '\n') {
                        _f.control_value_2 = panel_controls[panel_control].value;
                    }
                    else {
                        _f.control_value_2 = page_controls[active_control].value;
                    }
                    chassis[page_choice_1][page_choice_2].driver_aids =
                        chassis[page_choice_1][page_choice_2].driver_aids ^
                        (1 << _f.control_value_2);
                    chassis[page_choice_1][page_choice_2].weight =
                        chassis_parts_score(page_choice_1, page_choice_2);
                    if (ui_mode == '\n') {
                        _f.control_value = panel_controls[panel_control].value;
                    }
                    else {
                        _f.control_value = page_controls[active_control].value;
                    }
                    FUN_00459650(_f.control_value, 1);
                    draw_chassis_weight(page_choice_1, page_choice_2, 0xf, 0x31, 1);
                }
                if ((network_mode != 0) && (page_context == 0)) {
                    _f.row = page_choice_1 * 3 + page_choice_2;
                    _f.driver_aids = chassis[page_choice_1][page_choice_2].driver_aids;
                    send_car_action(0, _f.row, 0xca, _f.driver_aids, 0);
                }
            }
        }
        break;
    }
    if (_f.local_8 == 1) {
        show_page(0);
    }
}
