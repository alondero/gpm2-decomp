// MATCH: exact
// Oracle function at virtual address 0x0052d820.

#include "control.h"
#include "car.h"

extern int prefers_two_cars_page;
extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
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
extern char DAT_0071c658[];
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
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        int local_28;
        int value;
        int local_20;
        int car;
        int i;
        int control;
        int other_control;
        int local_c;
        int control_3;
        int control_value;
    } _f;
#pragma pack(pop)

    if (active_control >= 0) {
        if (ui_mode == 0xa) {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        _f.local_c = _f.control_value & 1;
        if (_f.control_value >= 0x28 && _f.control_value <= 0x3c) {
            if (_f.control_value % 0xa < 5) {
                _f.local_c = 0;
            }
            else {
                _f.local_c = 1;
            }
        }
        _f.car = *(short *)(shown_cars + _f.local_c * 2);
        focus_car = _f.car;
    }
    else {
        _f.control_value = 0;
    }
    if (_f.car != -1) {
        switch (_f.control_value) {
        case 0xa:
        case 0xb:
            if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
                return;
            }
            if (cars[focus_car].pit_request == 0) {
                cars[focus_car].pit_request = 1;
                add_two_cars_message(0xf, _f.car, cars[_f.car].pit_request);
            }
            else {
                if (cars[focus_car].pit_request == 1) {
                    cars[focus_car].pit_request = 0;
                    add_two_cars_message(0xf, _f.car, cars[_f.car].pit_request);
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
            page_choice_1 = (_f.control_value - 0xe) / 2 + 4;
            request_race_list_page();
            break;
        case 0x1e:
            if (network_mode != 0) {
                break;
            }
            _f.other_control = race_team;
            watch_next_team();
            if ((race_team + 0) != _f.other_control) {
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
            _f.control = find_control(_f.local_c * 5 + 0x28);
            if (_f.control_value < 0x32) {
                *(char *)((int)((unsigned int)((_f.control_value + 0)) - 0x28) + _f.local_c * 5 + focus_car * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
            }
            else {
                if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
                    return;
                }
                _f.control_3 = 0;
                for (_f.i = 0; _f.i < 4; _f.i++) {
                    if (*(unsigned char *)(focus_car * 0x606 + _f.i + DAT_00638ba8 + 0x5e) == 0xff) {
                        if (cars[focus_car].lap_target < _f.control_3 + 0xa) {
                            *(char *)(focus_car * 0x606 + _f.i + DAT_00638ba8 + 0x5e) = *(char *)(focus_car * 0x606 + DAT_00638ba8 + 0x1e);
                        }
                        else {
                            *(char *)(focus_car * 0x606 + _f.i + DAT_00638ba8 + 0x5e) = _f.control_3 + 0xa;
                        }
                        break;
                    }
                    else {
                        _f.control_3 = *(unsigned char *)(focus_car * 0x606 + _f.i + DAT_00638ba8 + 0x5e);
                    }
                }
            }
            _f.control_3 = find_control(_f.local_c * 5 + 0x32);
            sort_pit_laps(cars[focus_car].team);
            _f.i = 0;
            _f.other_control = _f.control;
            for (; _f.i < 4; _f.other_control++, _f.i++, _f.control_3++) {
                sprintf((int)(page_text + _f.other_control * 0x32), (int)DAT_0071c658, *(unsigned char *)(focus_car * 0x606 + _f.i + DAT_00638ba8 + 0x5e));
                if (*(unsigned char *)(focus_car * 0x606 + _f.i + DAT_00638ba8 + 0x5e) == 0xff) {
                    disable_control(_f.other_control);
                    enable_control(_f.control_3, 0);
                    restore_control_area(_f.control_3, 0);
                }
                else {
                    disable_control(_f.control_3);
                    enable_control(_f.other_control, 0);
                }
            }
            show_area(page_controls[_f.control].left, page_controls[_f.control].top, 0x87, 0x14);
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
            _f.local_20 = 0;
            _f.other_control = (_f.control_value - 0x3c) / 2;
            _f.local_28 = ((short (*)[771])((int)&cars[0].pace))[((&focus_car)[0] + 0)][_f.other_control];
            _f.value = (mouse_x - page_controls[active_control].left) - 2;
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, _f.other_control + 1, _f.value, 0);
            }
            set_race_slider(_f.other_control, _f.value);
            if (_f.local_28 != _f.value) {
                draw_two_cars_panel(1, 1);
            }
            break;
        }
    }
    switch (_f.control_value) {
    case 2:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bf0, (int)title_buffer, 0xff);
        _f.title_3 = (int)title_buffer;
        LoadStringA(app_instance, 0x1bef, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        if (show_message(main_window, _f.text_3, _f.title_3, 1) == 1) {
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
            _f.title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            show_message(main_window, _f.text_2, _f.title_2, 0);
        }
        else {
            page_choice_1 = 1;
            request_race_list_page();
        }
        break;
    case 0x20:
        if (leader_lap < 2) {
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title, 0);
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
