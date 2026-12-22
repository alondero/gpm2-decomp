// MATCH: exact
// Oracle function at virtual address 0x004585a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "chassis.h"

extern short page_context;
extern char DAT_006909d8;
extern char page_text;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_007178e8;
int advance_game(char key);
int load_large_buttons();
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page_busy(int flags);
int release_control(void);
int icon_bar_action(void);
int leave_car_pages();
int load_external_part_pictures(void);
unsigned int choose_next_seat(int seat);
int show_part_shelf_panel(void);
int show_wind_tunnel_page(void);
int show_other_car_designs_panel(void);
int show_copy_plans_panel(void);
int open_acquire_part_panel(char param_1);
int show_staff_time_panel(int param_1);
int offer_new_chassis(int team, int seat);
int show_car_report_page(int value);
int return_to_car_report();
int show_new_parts_panel(void);
int show_research_menu_page(void);
int start_session(int session);
int mechanics_have_work(int team, int work);
int open_pit_stops_page(int team, int seat, int context);
int sprintf();

void externals_page_action(void)
{
    int sel_j;
    char *the_s6;
    char *the_s2;
    char *the_s3;
    char *the_s8;
    char *this_s1;
    char *the_s7;
    char *the_s5;
    int the_result;
    char *the_s4;
    int the_valid;

    the_result = 0;
    the_valid = 1;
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
        else {
            if (player_team == page_choice_1) {
                if (offer_new_chassis(page_choice_1, page_choice_2) != 0) {
                    show_copy_plans_panel();
                }
                else {
                }
            }
            else {
                LoadStringA(app_instance, 0x1a1e, &title_buffer, 0xff);
                this_s1 = &title_buffer;
                LoadStringA(app_instance, 0x1a1d, &text_buffer, 0xff);
                the_s2 = &text_buffer;
                show_message(main_window, the_s2, this_s1, 0);
            }
        }
        return;
    case 3:
        load_large_buttons();
        if (page_context == 0) {
            leave_car_pages();
        }
        else if (page_context == 5) {
            open_pit_stops_page((int)player_team, page_choice_2, 0);
        }
        else if (page_context == 7) {
            return_to_car_report();
        }
        else if (page_context == 6) {
            show_research_menu_page();
        }
        else {
            start_session((int)page_context);
        }
        return;
    case 4:
        the_result = choose_next_seat(page_choice_2);
        sprintf((char *)&page_text + 0x47e, &DAT_007178e8,
            (int)chassis[page_choice_1][page_choice_2].ballast);
        break;
    default:
        sel_j = (ui_mode == '\n') ? panel_controls[panel_control].value
            : page_controls[active_control].value;
        if (sel_j >= 100) {
            load_large_buttons();
            icon_bar_action();
            return;
        }
    }
    if (((active_control != 0x14) && (the_result == 0)) && (player_team == page_choice_1)) {
        the_valid = offer_new_chassis(page_choice_1, page_choice_2);
    }
    if (((player_team == page_choice_1) || (active_control < 5)) && (the_valid != 0)) {
        switch(active_control) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
            page_choice_3 = active_control + 6;
            show_part_shelf_panel();
            break;
        case 0xd:
            show_car_report_page(2);
            break;
        case 0xe:
            if (page_context == 5) {
                LoadStringA(app_instance, 0x1aff, &title_buffer, 0xff);
                the_s3 = &title_buffer;
                LoadStringA(app_instance, 0x2395, &text_buffer, 0xff);
                the_s4 = &text_buffer;
                show_message(main_window, the_s4, the_s3, 0);
            }
            else if (page_context == 7) {
                LoadStringA(app_instance, 0x1aff, &title_buffer, 0xff);
                the_s5 = &title_buffer;
                LoadStringA(app_instance, 0x26ff, &text_buffer, 0xff);
                the_s6 = &text_buffer;
                show_message(main_window, the_s6, the_s5, 0);
            }
            else {
                if (mechanics_have_work((int)player_team, 0x32) == 1) {
                    DAT_006909d8 = 0;
                    show_wind_tunnel_page();
                }
            }
            break;
        case 0xf:
            show_staff_time_panel(2);
            break;
        case 0x10:
            show_new_parts_panel();
            break;
        }
    }
    else if (player_team != page_choice_1) {
        LoadStringA(app_instance, 0x1a20, &title_buffer, 0xff);
        the_s7 = &title_buffer;
        LoadStringA(app_instance, 0x1a1f, &text_buffer, 0xff);
        the_s8 = &text_buffer;
        show_message(main_window, the_s8, the_s7, 0);
        active_control = 9999;
    }
    if (the_valid == 0) {
        release_control();
    }
    if (the_result == 1) {
        load_external_part_pictures();
        show_page_busy(0);
    }
}
