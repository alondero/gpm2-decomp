// MATCH: exact
// Oracle function at virtual address 0x00416490.

#include "control.h"

extern int network_mode;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char marked_hire_seat;
extern unsigned char chosen_seat;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int refresh_panel();
extern int draw_pick_driver_to_hire_panel();
extern int open_driver_offer();
extern int driver_can_be_approached();
extern int show_formula_one_drivers_panel();
extern int show_free_drivers_panel();
extern int driver_has_next_contract();
extern int find_driver();
extern int show_message();
extern int show_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void pick_driver_to_hire_panel_action(void)
{
    int other_seat;
    int the_text;
    int text;
    int driver_2;
    int title_3;
    int title;
    int title_7;
    int text_2;
    int local_9;
    int local_14;
    int unread_8;

    unread_8 = chosen_seat;
    switch (panel_control) {
    case 0:
        close_panel(0);
        page_subject = player_team;
        if (network_mode != 0) {
            show_page(0);
        }
        return;
    case 1:
        driver_2 = find_driver(page_subject, marked_hire_seat) - 1;
        if (chosen_seat == 0xd) {
        }
        else {
            page_subject = chosen_seat;
            driver_2 = find_driver(page_subject, marked_hire_seat) - 1;
            local_9 = find_driver(player_team, page_choice_2) - 1;
            if (local_9 == -1 && driver_2 >= 0 && driver_can_be_approached(driver_2) == 0) {
                LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                title_3 = (int)title_buffer;
                LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                text = (int)text_buffer;
                show_message(main_window, text, title_3, 0);
            }
            else {
                if (driver_2 >= 0 && driver_has_next_contract(driver_2) == 1) {
                    LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                    title = (int)title_buffer;
                    LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                    text_2 = (int)text_buffer;
                    show_message(main_window, text_2, title, 0);
                }
                else {
                    if (driver_2 >= 0) {
                        close_panel(4);
                        page_choice_1 = driver_2;
                        open_driver_offer();
                    }
                }
            }
        }
        return;
    case 2:
        close_panel(4);
        show_formula_one_drivers_panel();
        return;
    case 3:
        close_panel(4);
        show_free_drivers_panel();
        return;
    default:
        if (ui_mode == 0xa) {
            local_14 = panel_controls[panel_control].value;
        }
        else {
            local_14 = page_controls[active_control].value;
        }
        if (mouse_x < 0x12c) {
            other_seat = 0;
        }
        else {
            if (mouse_x < 0x1b8) {
                other_seat = 1;
            }
            else {
                other_seat = 2;
            }
        }
        local_9 = find_driver(player_team, page_choice_2) - 1;
        driver_2 = find_driver(local_14, other_seat);
        if (driver_2 != 0 || local_14 == 0xd) {
            if (driver_2 > 0 && driver_has_next_contract(driver_2 - 1) != 0) {
                LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                title_7 = (int)title_buffer;
                LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                show_message(main_window, the_text, title_7, 0);
            }
            else {
                chosen_seat = (char)local_14;
                marked_hire_seat = (char)other_seat;
                draw_pick_driver_to_hire_panel();
                refresh_panel();
            }
        }
        return;
    }
}
