// MATCH: exact
// Oracle function at virtual address 0x0052d820.

#include "control.h"
#include "car.h"

extern int prefers_two_cars_page;
extern int network_player;
extern int network_mode;
extern short race_team;
extern short focus_car;
extern short page_context;
extern short leader_lap;
extern char shown_cars[];
extern short two_cars_view_on;
extern char session_started;
extern char page_text[];
extern int page_choice_1;
extern int mouse_x;
extern char text_buffer[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int show_area();
extern int show_message();
extern int find_control();
extern int disable_control();
extern int enable_control();
extern int restore_control_area();
extern int open_race_page();
extern int resume_race_clock();
extern int stop_race_clock();
extern int watch_next_team();
extern int store_window();
extern int end_race_session();
extern int set_race_slider();
extern int sort_pit_laps();
extern int show_driver_orders_panel();
extern int add_system_menu();
extern int open_live_results();
extern int open_two_cars_page();
extern int draw_two_cars_panel();
extern int add_two_cars_message();
extern int show_two_cars_message();
extern int request_race_list_page();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void two_cars_page_action(void)
{
    int h;
    int title_9;
    int the_control;
    int the_value;
    int local_1;
    int text_5;
    int control_value_2;
    int title_h;
    int text_3;
    int title_8;
    int control_3;
    int text_4;
    int local_28;
    int the_car;
    int local_15;
    int other_control_5;

    if (active_control >= 0) {
        if (ui_mode == 0xa) {
            control_value_2 = panel_controls[panel_control].value;
        }
        else {
            control_value_2 = page_controls[active_control].value;
        }
        local_15 = control_value_2 & 1;
        if (control_value_2 >= 0x28 && control_value_2 <= 0x3c) {
            if (control_value_2 % 0xa < 5) {
                local_15 = 0;
            }
            else {
                local_15 = 1;
            }
        }
        the_car = *(short *)(shown_cars + local_15 * 2);
        focus_car = the_car;
    }
    else {
        control_value_2 = 0;
    }
    if (the_car != -1) {
        switch (control_value_2) {
        case 0xa:
        case 0xb:
            if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
                return;
            }
            if (cars[focus_car].pit_request == 0) {
                cars[focus_car].pit_request = 1;
                add_two_cars_message(0xf, the_car, cars[the_car].pit_request);
            }
            else {
                if (cars[focus_car].pit_request == 1) {
                    cars[focus_car].pit_request = 0;
                    add_two_cars_message(0xf, the_car, cars[the_car].pit_request);
                }
            }
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, 5, cars[focus_car].pit_request, 0);
            }
            break;
        case 0xc:
        case 0xd:
            page_context = 1;
            show_driver_orders_panel();
            break;
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            page_choice_1 = (control_value_2 - 0xe) / 2 + 4;
            request_race_list_page();
            break;
        case 0x1e:
            if (network_mode != 0) {
                break;
            }
            other_control_5 = race_team;
            watch_next_team();
            if (race_team != other_control_5) {
                open_two_cars_page();
            }
            break;
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3a:
            the_control = find_control(local_15 * 5 + 0x28);
            if (control_value_2 < 0x32) {
                cars[focus_car].pit_lap[control_value_2 - 0x28 + local_15 * 5] = atoi((int)(page_text + active_control * 0x32));
            }
            else {
                if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
                    return;
                }
                control_3 = 0;
                for (h = 0; h < 4; h++) {
                    if (cars[focus_car].pit_lap[h] == 0xff) {
                        if (cars[focus_car].lap_target < control_3 + 0xa) {
                            cars[focus_car].pit_lap[h] = cars[focus_car].lap_target;
                        }
                        else {
                            cars[focus_car].pit_lap[h] = control_3 + 0xa;
                        }
                        break;
                    }
                    else {
                        control_3 = cars[focus_car].pit_lap[h];
                    }
                }
            }
            control_3 = find_control(local_15 * 5 + 0x32);
            sort_pit_laps(cars[focus_car].team);
            h = 0;
            other_control_5 = the_control;
            for (; h < 4; other_control_5++, h++, control_3++) {
                sprintf((int)(page_text + other_control_5 * 0x32), "%d", cars[focus_car].pit_lap[h]);
                if (cars[focus_car].pit_lap[h] == 0xff) {
                    disable_control(other_control_5);
                    enable_control(control_3, 0);
                    restore_control_area(control_3, 0);
                }
                else {
                    disable_control(control_3);
                    enable_control(other_control_5, 0);
                }
            }
            show_area(page_controls[the_control].left, page_controls[the_control].top, 0x87, 0x14);
            store_window(0, main_window);
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, 0xb, focus_car, 0);
            }
            if (session_started != 0) {
                resume_race_clock();
            }
            break;
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x50:
            local_1 = 0;
            other_control_5 = (control_value_2 - 0x3c) / 2;
            local_28 = (&cars[focus_car].pace)[other_control_5];
            the_value = (mouse_x - page_controls[active_control].left) - 2;
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, other_control_5 + 1, the_value, 0);
            }
            set_race_slider(other_control_5, the_value);
            if (local_28 != the_value) {
                draw_two_cars_panel(1, 1);
            }
            break;
        }
    }
    switch (control_value_2) {
    case 2:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bf0, (int)title_buffer, 0xff);
        title_8 = (int)title_buffer;
        LoadStringA(app_instance, 0x1bef, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        if (show_message(main_window, text_3, title_8, 1) == 1) {
            end_race_session();
        }
        else {
            resume_race_clock();
        }
        break;
    case 1:
        send_race_action(0, 0, 0xe, 0, 0);
        two_cars_view_on = 0;
        prefers_two_cars_page = 0;
        two_cars_view_on = 0;
        open_race_page();
        resume_race_clock();
        if (network_mode != 0) {
            add_system_menu();
        }
        break;
    case 3:
        add_two_cars_message(0xe, 0xa, 1);
        break;
    case 5:
        show_two_cars_message();
        break;
    case 0x21:
        page_choice_1 = 9;
        request_race_list_page();
        break;
    case 0x1f:
        if (leader_lap < 2) {
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            title_h = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            text_4 = (int)text_buffer;
            show_message(main_window, text_4, title_h, 0);
        }
        else {
            page_choice_1 = 1;
            request_race_list_page();
        }
        break;
    case 0x20:
        if (leader_lap < 2) {
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            title_9 = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            text_5 = (int)text_buffer;
            show_message(main_window, text_5, title_9, 0);
        }
        else {
            page_choice_1 = 0;
            request_race_list_page();
        }
        break;
    case 0x22:
        page_context = 1;
        page_choice_1 = 2;
        request_race_list_page();
        break;
    case 0x23:
        page_choice_1 = 3;
        request_race_list_page();
        break;
    case 0x24:
        open_live_results();
        break;
    case 0x25:
        add_two_cars_message(0xb, -1, -1);
        break;
    }
    if (active_control == -2) {
        stop_race_clock();
    }
}
