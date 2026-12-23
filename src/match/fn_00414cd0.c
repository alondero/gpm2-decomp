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
    int the_text;
    int this_title;
    int title_6;
    int format_k;
    int control_value_9;
    int title;
    int format_j;
    int control_value_8;
    int text_p;
    int title_e;
    int title_5;
    int format_i;
    int title_4;
    int format_9;
    int this_format;
    int title_3;
    int format_8;
    int the_title;
    int format_7;
    int title_2;
    int format_6;
    int format;
    int this_text;
    int title_a;
    struct {
        char data;
        char local_df;
        char buffer[54];
    } packet_3;
    int this_amount;
    int control_2;
    int driver_2;
    int the_races;
    char text_9[152];

    control_2 = panel_control;
    switch (control_2) {
    case 0:
        close_panel(0);
        return;
    case 1:
        page_subject = *(short *)player_team;
        driver_2 = find_driver(*(short *)player_team, page_choice_2) - 1;
        if (driver_2 == -1) {
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            title_a = (int)title_buffer;
            LoadStringA(app_instance, 0x2200, (int)text_buffer, 0xff);
            this_text = (int)text_buffer;
            show_message(main_window, this_text, title_a, 0);
        }
        else {
            if (driver_2 >= 0 && contract_can_be_offered(*(short *)player_team, page_choice_2) == 0) {
                if (teams[*(short *)player_team].contracts[page_choice_2 + 4].person == driver_2) {
                    LoadStringA(app_instance, 0x3b71, (int)text_buffer, 0xff);
                    format = (int)text_buffer;
                    sprintf((int)text_9, format, driver_name(driver_2));
                }
                else {
                    LoadStringA(app_instance, 0x2206, (int)text_buffer, 0xff);
                    format_6 = (int)text_buffer;
                    sprintf((int)text_9, format_6, driver_name(driver_2));
                }
                LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                title_2 = (int)text_buffer;
                show_message(main_window, (int)text_9, title_2, 0);
            }
            else {
                if (contract_is_signed(*(short *)player_team, page_choice_2) != 0) {
                    the_races = contract_races_to_come(*(short *)player_team, page_choice_2);
                    driver_2 = signed_person(*(short *)player_team, page_choice_2);
                    LoadStringA(app_instance, 0x3af4, (int)text_buffer, 0xff);
                    format_7 = (int)text_buffer;
                    sprintf((int)text_9, format_7, driver_name(driver_2), the_races);
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    the_title = (int)text_buffer;
                    if (show_message(main_window, (int)text_9, the_title, 4) == 7) {
                        return;
                    }
                }
                if (driver_has_next_contract(driver_2) != 0) {
                    LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                    format_8 = (int)text_buffer;
                    sprintf((int)text_9, format_8, driver_name(driver_2));
                    LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                    title_3 = (int)title_buffer;
                    show_message(main_window, (int)text_9, title_3, 0);
                }
                else {
                    page_choice_1 = driver_2;
                    close_panel(4);
                    open_driver_offer();
                }
            }
        }
        return;
    case 2:
        driver_2 = find_driver(*(short *)player_team, page_choice_2) - 1;
        if (driver_2 >= 0 && contract_can_be_offered(*(short *)player_team, page_choice_2) == 0) {
            if (teams[*(short *)player_team].contracts[page_choice_2 + 4].person == driver_2) {
                LoadStringA(app_instance, 0x3b71, (int)text_buffer, 0xff);
                this_format = (int)text_buffer;
                sprintf((int)text_9, this_format, driver_name(driver_2));
            }
            else {
                LoadStringA(app_instance, 0x2206, (int)text_buffer, 0xff);
                format_9 = (int)text_buffer;
                sprintf((int)text_9, format_9, driver_name(driver_2));
            }
            LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
            title_4 = (int)text_buffer;
            show_message(main_window, (int)text_9, title_4, 0);
            return;
        }
        else {
            if (contract_is_signed(*(short *)player_team, page_choice_2) != 0) {
                the_races = contract_races_to_come(*(short *)player_team, page_choice_2);
                driver_2 = signed_person(*(short *)player_team, page_choice_2);
                if (the_races != 0) {
                    LoadStringA(app_instance, 0x3af4, (int)text_buffer, 0xff);
                    format_i = (int)text_buffer;
                    sprintf((int)text_9, format_i, driver_name(driver_2), the_races);
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    title_5 = (int)text_buffer;
                    if (show_message(main_window, (int)text_9, title_5, 4) == 7) {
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
            title_e = (int)title_buffer;
            LoadStringA(app_instance, 0x23b0, (int)text_buffer, 0xff);
            text_p = (int)text_buffer;
            show_message(main_window, text_p, title_e, 0);
        }
        else {
            close_panel(4);
            show_driver_new_role_panel();
        }
        return;
    case 4:
    case 5:
        if (ui_mode == 0xa) {
            control_value_8 = panel_controls[panel_control].value;
        }
        else {
            control_value_8 = page_controls[active_control].value;
        }
        if (control_value_8 == 1) {
            this_amount = next_contract_salary(*(short *)player_team, page_choice_2);
            LoadStringA(app_instance, 0x1fdf, (int)text_buffer, 0xff);
            format_j = (int)text_buffer;
            sprintf((int)text_9, format_j, money_text(this_amount));
            LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
            title = (int)text_buffer;
            if (show_message(main_window, (int)text_9, title, 1) == 1) {
                unsaved_changes = 1;
                book_payment(*(short *)player_team, 0xe, this_amount);
                (teams[*(short *)player_team].dismissals)++;
                teams[*(short *)player_team].contracts[page_choice_2 + 4].is_signed = 0;
                if (network_mode != 0) {
                    memcpy((int)packet_3.buffer, (int)(&teams[*(short *)player_team].contracts[page_choice_2 + 4]), 0x34);
                    packet_3.data = *(char *)player_team;
                    packet_3.local_df = page_choice_2 + 4;
                    send_packet(0x4a, 0, 0xfe, 0, (int)&packet_3.data, 0x36);
                }
                close_panel(4);
                draw_team_bar(1);
                draw_signed_driver(*(short *)player_team, page_choice_2, 1);
                show_driver_options_panel();
            }
        }
        else {
            if (ui_mode == 0xa) {
                control_value_9 = panel_controls[panel_control].value;
            }
            else {
                control_value_9 = page_controls[active_control].value;
            }
            if (control_value_9 == 2) {
                driver_2 = find_driver(*(short *)player_team, 2) - 1;
                this_amount = contract_value(driver_2);
                LoadStringA(app_instance, 0x1fde, (int)text_buffer, 0xff);
                format_k = (int)text_buffer;
                sprintf((int)text_9, format_k, driver_name(driver_2), money_text(this_amount));
                LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                title_6 = (int)text_buffer;
                if (show_message(main_window, (int)text_9, title_6, 1) == 1) {
                    unsaved_changes = 1;
                    book_payment(*(short *)player_team, 0xe, this_amount);
                    (teams[*(short *)player_team].dismissals)++;
                    drivers[driver_2].team = 0xe;
                    drivers[driver_2].absence_cause = 0;
                    drivers[driver_2].absence_races = 0;
                    send_driver_teams();
                    close_panel(4);
                    show_page(0);
                    LoadStringA(app_instance, 0x12e, (int)title_buffer, 0xff);
                    this_title = (int)title_buffer;
                    LoadStringA(app_instance, 0x2768, (int)text_buffer, 0xff);
                    the_text = (int)text_buffer;
                    show_message(main_window, the_text, this_title, 0);
                }
            }
        }
        return;
    }
}
