// MATCH: exact
// Oracle function at virtual address 0x00414cd0.

#include "control.h"
#include "driver.h"
#include "team.h"

extern int network_mode;
extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern char text_buffer[];
extern char player_team[];
extern char title_buffer[];
extern int page_subject;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int driver_name();
extern int draw_team_bar();
extern int draw_signed_driver();
extern int show_driver_options_panel();
extern int show_driver_new_role_panel();
extern int show_pick_driver_to_hire_panel();
extern int open_driver_offer();
extern int contract_value();
extern int contract_is_signed();
extern int signed_person();
extern int driver_has_next_contract();
extern int contract_can_be_offered();
extern int contract_races_to_come();
extern int next_contract_salary();
extern int send_driver_teams();
extern int find_driver();
extern int show_message();
extern int show_page();
extern int book_payment();
extern int money_text();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void driver_options_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int title_2;
        int format;
        int control_value;
        int title_3;
        int format_2;
        int control_value_2;
        int text_2;
        int title_4;
        int title_5;
        int format_3;
        int title_6;
        int format_4;
        int format_5;
        int title_7;
        int format_6;
        int title_8;
        int format_7;
        int title_9;
        int format_8;
        int format_9;
        int text_3;
        int title_10;
        char data;
        char local_df;
        char buffer[54];
        int amount;
        int control;
        int driver;
        int local_9c;
        char text_4[152];
    } _f;
#pragma pack(pop)

    _f.control = panel_control;
    switch (_f.control) {
    case 0:
        close_panel(0);
        return;
    case 1:
        page_subject = *(short *)player_team;
        _f.driver = find_driver(*(short *)player_team, page_choice_2) - 1;
        if (_f.driver == -1) {
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.title_10 = (int)title_buffer;
            LoadStringA(app_instance, 0x2200, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            show_message(main_window, _f.text_3, _f.title_10, 0);
        }
        else {
            if (_f.driver >= 0 && contract_can_be_offered(*(short *)player_team, page_choice_2) == 0) {
                if (teams[*(short *)player_team].contracts[page_choice_2 + 4].person == _f.driver) {
                    LoadStringA(app_instance, 0x3b71, (int)text_buffer, 0xff);
                    _f.format_9 = (int)text_buffer;
                    sprintf((int)_f.text_4, _f.format_9, driver_name(_f.driver));
                }
                else {
                    LoadStringA(app_instance, 0x2206, (int)text_buffer, 0xff);
                    _f.format_8 = (int)text_buffer;
                    sprintf((int)_f.text_4, _f.format_8, driver_name(_f.driver));
                }
                LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                _f.title_9 = (int)text_buffer;
                show_message(main_window, (int)_f.text_4, _f.title_9, 0);
            }
            else {
                if (contract_is_signed(*(short *)player_team, page_choice_2) != 0) {
                    _f.local_9c = contract_races_to_come(*(short *)player_team, page_choice_2);
                    _f.driver = signed_person(*(short *)player_team, page_choice_2);
                    LoadStringA(app_instance, 0x3af4, (int)text_buffer, 0xff);
                    _f.format_7 = (int)text_buffer;
                    sprintf((int)_f.text_4, _f.format_7, driver_name(_f.driver), _f.local_9c);
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.title_8 = (int)text_buffer;
                    if (show_message(main_window, (int)_f.text_4, _f.title_8, 4) == 7) {
                        return;
                    }
                }
                if (driver_has_next_contract(_f.driver) != 0) {
                    LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                    _f.format_6 = (int)text_buffer;
                    sprintf((int)_f.text_4, _f.format_6, driver_name(_f.driver));
                    LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                    _f.title_7 = (int)title_buffer;
                    show_message(main_window, (int)_f.text_4, _f.title_7, 0);
                }
                else {
                    page_choice_1 = _f.driver;
                    close_panel(4);
                    open_driver_offer();
                }
            }
        }
        return;
    case 2:
        _f.driver = find_driver(*(short *)player_team, page_choice_2) - 1;
        if (_f.driver >= 0 && contract_can_be_offered(*(short *)player_team, page_choice_2) == 0) {
            if (teams[*(short *)player_team].contracts[page_choice_2 + 4].person == _f.driver) {
                LoadStringA(app_instance, 0x3b71, (int)text_buffer, 0xff);
                _f.format_5 = (int)text_buffer;
                sprintf((int)_f.text_4, _f.format_5, driver_name(_f.driver));
            }
            else {
                LoadStringA(app_instance, 0x2206, (int)text_buffer, 0xff);
                _f.format_4 = (int)text_buffer;
                sprintf((int)_f.text_4, _f.format_4, driver_name(_f.driver));
            }
            LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
            _f.title_6 = (int)text_buffer;
            show_message(main_window, (int)_f.text_4, _f.title_6, 0);
            return;
        }
        else {
            if (contract_is_signed(*(short *)player_team, page_choice_2) != 0) {
                _f.local_9c = contract_races_to_come(*(short *)player_team, page_choice_2);
                _f.driver = signed_person(*(short *)player_team, page_choice_2);
                if (_f.local_9c != 0) {
                    LoadStringA(app_instance, 0x3af4, (int)text_buffer, 0xff);
                    _f.format_3 = (int)text_buffer;
                    sprintf((int)_f.text_4, _f.format_3, driver_name(_f.driver), _f.local_9c);
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.title_5 = (int)text_buffer;
                    if (show_message(main_window, (int)_f.text_4, _f.title_5, 4) == 7) {
                        return;
                    }
                }
            }
        }
        close_panel(4);
        show_pick_driver_to_hire_panel();
        return;
    case 3:
        if (page_choice_2 == 2 && find_driver(*(short *)player_team, 2) == 0) {
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.title_4 = (int)title_buffer;
            LoadStringA(app_instance, 0x23b0, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            show_message(main_window, _f.text_2, _f.title_4, 0);
        }
        else {
            close_panel(4);
            show_driver_new_role_panel();
        }
        return;
    case 4:
    case 5:
        if (ui_mode == 0xa) {
            _f.control_value_2 = panel_controls[panel_control].value;
        }
        else {
            _f.control_value_2 = page_controls[active_control].value;
        }
        if (_f.control_value_2 == 1) {
            _f.amount = next_contract_salary(*(short *)player_team, page_choice_2);
            LoadStringA(app_instance, 0x1fdf, (int)text_buffer, 0xff);
            _f.format_2 = (int)text_buffer;
            sprintf((int)_f.text_4, _f.format_2, money_text(_f.amount));
            LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
            _f.title_3 = (int)text_buffer;
            if (show_message(main_window, (int)_f.text_4, _f.title_3, 1) == 1) {
                unsaved_changes = 1;
                book_payment(*(short *)player_team, 0xe, _f.amount);
                (teams[*(short *)player_team].dismissals)++;
                teams[*(short *)player_team].contracts[page_choice_2 + 4].is_signed = 0;
                if (network_mode != 0) {
                    memcpy((int)_f.buffer, (int)(&teams[*(short *)player_team].contracts[page_choice_2 + 4]), 0x34);
                    _f.data = *(char *)player_team;
                    _f.local_df = page_choice_2 + 4;
                    send_packet(0x4a, 0, 0xfe, 0, (int)&_f.data, 0x36);
                }
                close_panel(4);
                draw_team_bar(1);
                draw_signed_driver(*(short *)player_team, page_choice_2, 1);
                show_driver_options_panel();
            }
        }
        else {
            if (ui_mode == 0xa) {
                _f.control_value = panel_controls[panel_control].value;
            }
            else {
                _f.control_value = page_controls[active_control].value;
            }
            if (_f.control_value == 2) {
                _f.driver = find_driver(*(short *)player_team, 2) - 1;
                _f.amount = contract_value(_f.driver);
                LoadStringA(app_instance, 0x1fde, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)_f.text_4, _f.format, driver_name(_f.driver), money_text(_f.amount));
                LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                _f.title_2 = (int)text_buffer;
                if (show_message(main_window, (int)_f.text_4, _f.title_2, 1) == 1) {
                    unsaved_changes = 1;
                    book_payment(*(short *)player_team, 0xe, _f.amount);
                    (teams[*(short *)player_team].dismissals)++;
                    drivers[_f.driver].team = 0xe;
                    drivers[_f.driver].absence_cause = 0;
                    drivers[_f.driver].absence_races = 0;
                    send_driver_teams();
                    close_panel(4);
                    show_page(0);
                    LoadStringA(app_instance, 0x12e, (int)title_buffer, 0xff);
                    _f.title = (int)title_buffer;
                    LoadStringA(app_instance, 0x2768, (int)text_buffer, 0xff);
                    _f.text = (int)text_buffer;
                    show_message(main_window, _f.text, _f.title, 0);
                }
            }
        }
        return;
    }
}
