// MATCH: exact
// Oracle function at virtual address 0x00455820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern short page_context;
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
int advance_game(char key);
int load_large_buttons();
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page_busy(int flags);
int release_control(void);
int icon_bar_action(void);
int leave_car_pages();
int load_internal_part_pictures(void);
unsigned int choose_next_seat(int seat);
int show_part_shelf_panel(void);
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
int open_pit_stops_page(int team, int seat, int context);

void internals_page_action(void)
{
#pragma pack(push, 1)
    struct {
        char * s4;
        char * s3;
        int sel;
        char * s2;
        char * s1;
        unsigned char bvar;
        unsigned char _pad1[3];
        int valid;
        int result;
    } _f;
#pragma pack(pop)

    _f.bvar = 0;
    _f.result = 0;
    _f.valid = 1;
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
                LoadStringA(app_instance, 0x1a05, &title_buffer, 0xff);
                _f.s1 = &title_buffer;
                LoadStringA(app_instance, 0x1a04, &text_buffer, 0xff);
                _f.s2 = &text_buffer;
                show_message(main_window, _f.s2, _f.s1, 0);
            }
        }
        return;
    case 3:
        if (page_context == 0) {
            leave_car_pages();
        }
        else if (page_context == 5) {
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
        return;
    case 4:
        _f.result = choose_next_seat(page_choice_2);
        break;
    default:
        _f.sel = ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value;
        if (_f.sel >= 100) {
            load_large_buttons();
            icon_bar_action();
            return;
        }
    }
    if ((_f.result == 0) && (player_team == page_choice_1)) {
        _f.valid = offer_new_chassis(page_choice_1, page_choice_2);
    }
    if (((((player_team == page_choice_1) || (active_control < 5)) || (active_control == 0x14)) ||
        (active_control == 0x15)) && (_f.valid != 0)) {
        switch(active_control) {
        case 0xe:
            show_car_report_page(3);
            break;
        case 0xf:
            show_staff_time_panel(2);
            break;
        case 0x10:
            show_new_parts_panel();
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
            if (active_control == 0xd) {
                page_choice_3 = 10;
            }
            else {
                page_choice_3 = active_control - 5;
            }
            show_part_shelf_panel();
            break;
        }
    }
    else if (player_team != page_choice_1) {
        LoadStringA(app_instance, 0x1a07, &title_buffer, 0xff);
        _f.s3 = &title_buffer;
        LoadStringA(app_instance, 0x1a06, &text_buffer, 0xff);
        _f.s4 = &text_buffer;
        show_message(main_window, _f.s4, _f.s3, 0);
        active_control = 9999;
    }
    if (_f.valid == 0) {
        release_control();
    }
    if (_f.result == 1) {
        load_internal_part_pictures();
        show_page_busy(0);
    }
}
