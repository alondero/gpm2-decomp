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
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(int a1);
int icon_bar_action(void);
int FUN_00453950();
int FUN_00459650(unsigned int param_1, int param_2);
unsigned int FUN_00459df0(int param_1);
int FUN_00459eb0(int param_1, int param_2);
int FUN_0045a1d0(unsigned int param_1, int param_2, int param_3, int param_4, int param_5);
int show_other_car_designs_panel(void);
int show_copy_plans_panel(void);
int FUN_00462e60(char param_1);
int FUN_004655a0(int param_1, int param_2);
int FUN_00467da0();
int show_research_menu_page(void);
int start_session(int param_1);
int FUN_0049d370(int param_1);
int FUN_005135d0(int a1, int a2, int a3);
int send_race_action(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_005329d0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);

void driver_aids_page_action(void)
{
#pragma pack(push, 1)
    struct {
        unsigned int local_30;
        int local_2c;
        unsigned int local_28;
        char * text2;
        char * caption2;
        int local_1c;
        char * text;
        char * caption;
        int row;
        int iVar2;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.iVar2 = 0;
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
            _f.local_1c = panel_controls[panel_control].value;
        }
        else {
            _f.local_1c = page_controls[active_control].value;
        }
        if (_f.local_1c >= 100) {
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
                        _f.local_28 = panel_controls[panel_control].value;
                    }
                    else {
                        _f.local_28 = page_controls[active_control].value;
                    }
                    if (FUN_0049d370(_f.local_28) != 0) {
                        chassis[page_choice_1][page_choice_2].field_56[6] = 0;
                    }
                    if (ui_mode == '\n') {
                        _f.local_2c = panel_controls[panel_control].value;
                    }
                    else {
                        _f.local_2c = page_controls[active_control].value;
                    }
                    chassis[page_choice_1][page_choice_2].driver_aids =
                        chassis[page_choice_1][page_choice_2].driver_aids ^
                        (1 << _f.local_2c);
                    chassis[page_choice_1][page_choice_2].weight =
                        FUN_00459eb0(page_choice_1, page_choice_2);
                    if (ui_mode == '\n') {
                        _f.local_30 = panel_controls[panel_control].value;
                    }
                    else {
                        _f.local_30 = page_controls[active_control].value;
                    }
                    FUN_00459650(_f.local_30, 1);
                    FUN_0045a1d0(page_choice_1, page_choice_2, 0xf, 0x31, 1);
                }
                if ((network_mode != 0) && (page_context == 0)) {
                    _f.row = page_choice_1 * 3 + page_choice_2;
                    _f.iVar2 = chassis[page_choice_1][page_choice_2].driver_aids;
                    FUN_005329d0(0, _f.row, 0xca, _f.iVar2, 0);
                }
            }
        }
        break;
    }
    if (_f.local_8 == 1) {
        show_page(0);
    }
}
