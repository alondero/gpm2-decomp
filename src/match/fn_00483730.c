// MATCH: exact
// Oracle function at virtual address 0x00483730.

#include "car.h"

extern char DAT_0050beb0[];
extern int DAT_0054df34;
extern int network_player;
extern int network_mode;
extern int current_music;
extern char DAT_005caf64;
extern int DAT_0061b23c;
extern int DAT_0061b258;
extern int DAT_00638ba8;
extern char grid_slots[];
extern short race_team;
extern int DAT_00638cf4;
extern short focus_car;
extern short page_context;
extern short DAT_00645fc6;
extern unsigned char DAT_0064604e;
extern unsigned char DAT_00661100;
extern short DAT_0066d264;
extern short car_count;
extern int DAT_0066d3b8;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern short race_seat;
extern char DAT_006811a0[];
extern int DAT_0068ec62;
extern char DAT_0068ec6e[];
extern int page_flags;
extern char page_text[];
extern char DAT_00692f74[];
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int mouse_x;
extern char text_buffer[];
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_flags;
extern int panel_control;
extern int active_control;
extern short track_number;
extern char DAT_00718868[];
extern int save_file();
extern int show_message();
extern int FUN_00481050();
extern int FUN_00481810();
extern int draw_race_buttons();
extern int update_race_panel();
extern int FUN_00484bc0();
extern int show_pick_car_on_track_page();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int FUN_0048a030();
extern int FUN_00494590();
extern int FUN_004a1850();
extern int show_next_car();
extern int FUN_004a1eb0();
extern int FUN_004a2050();
extern int show_grid_editor_page();
extern int FUN_004a83c0();
extern int FUN_004b3930();
extern int FUN_004b3970();
extern int close_windows();
extern int FUN_004f4b70();
extern int redraw_window();
extern int window_is_open();
extern int find_window();
extern int FUN_004f6310();
extern int FUN_004f6880();
extern int FUN_004f7480();
extern int FUN_004f7650();
extern int store_window();
extern int push_window();
extern int pop_window();
extern int send_packet();
extern int FUN_0050bf00();
extern int FUN_0050c600();
extern int FUN_00511840();
extern int FUN_00511b00();
extern int show_weather_report_panel();
extern int FUN_00512650();
extern int FUN_00513120();
extern int FUN_005131c0();
extern int FUN_00516750();
extern int FUN_0051dfa0();
extern int show_driver_orders_panel();
extern int car_is_running();
extern int show_track_edit_page();
extern int open_two_cars_page();
extern int FUN_0052f410();
extern int FUN_00532820();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void race_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        char local_94[100];
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    if (active_control >= 0) {
        _f.local_4 = *(int *)(DAT_00692f9c + (active_control << 6));
    }
    switch (_f.local_4) {
    case 0x46:
        DAT_0064604e++;
        if (DAT_0064604e == 3) {
            DAT_0064604e = 0;
        }
        FUN_00481810(1);
        break;
    case 0x30:
        page_choice_1 = 9;
        FUN_00532820();
        break;
    case 1:
        if ((race_flags & 8) != 0 && cars[0].laps_since_pit > 0 && (race_flags & 0x80) != 0) {
            _f.local_14 = 0x82;
            for (_f.local_c = 0; car_count > _f.local_c; _f.local_c++) {
                cars[_f.local_c].track_position = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.local_c].x = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.local_c].y = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.local_c].heading = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.local_c].lane_target = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.local_c].lane_offset = cars[_f.local_c].lane_target;
            }
            cars[2].laps_since_pit = 0;
            cars[1].laps_since_pit = cars[2].laps_since_pit;
            cars[0].laps_since_pit = cars[1].laps_since_pit;
            cars[2].laps_since_pit = 0;
            cars[1].laps_since_pit = cars[2].laps_since_pit;
            cars[0].laps_since_pit = cars[1].laps_since_pit;
            race_flags = race_flags & 0xff7f;
            FUN_0048a030();
            FUN_004a1850();
        }
        if ((race_flags & 0x200) == 0) {
            race_flags = race_flags | 0x200;
        }
        start_race_clock();
        break;
    case 4:
        break;
    case 5:
        if (network_mode != 0) {
            break;
        }
        FUN_004a1eb0();
    case 6:
        if (_f.local_4 == 6) {
            show_next_car();
            if (network_mode != 0) {
                send_race_action(0, focus_car, 0xf, network_player, 0);
            }
        }
        FUN_00484bc0(focus_car);
        store_window(0, main_window);
        update_race_panel(0xffff, 1);
        FUN_004a1850();
        FUN_00512650((int)DAT_00718868);
        if ((race_flags & 0x100) == 0 && session_type == 5) {
            FUN_00494590(0, 1);
        }
        break;
    case 7:
        if (network_mode != 0) {
        }
        DAT_00661100 = (mouse_x - *(int *)(DAT_00692f74 + (active_control << 6))) + 2;
        DAT_00661100 = DAT_00661100 > 8 ? DAT_00661100 : 8;
        update_race_panel(0x20, 1);
        if (network_mode != 0 && !((_f.local_98 = ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) != 0)) {
            _f.local_20 = 0;
            _f.local_1c = 0x6d;
            _f.local_18 = DAT_00661100;
            send_packet(0x33, 0, 0xfe, 0, (int)&_f.local_20, 0xc);
        }
        break;
    case 0xa:
    case 0xb:
    case 0xc:
    case 0x10:
        switch (_f.local_4) {
        case 0xa:
            if (window_is_open(5) != 0) {
                FUN_004f4b70(5);
            }
            else {
                FUN_004f7480();
            }
            break;
        case 0xb:
            if (window_is_open(3) != 0) {
                FUN_004f4b70(3);
            }
            else {
                FUN_004f6880();
            }
            break;
        case 0xc:
            if (window_is_open(6) != 0) {
                FUN_004f4b70(6);
            }
            else {
                FUN_004f7650();
            }
            break;
        case 0x10:
            race_flags = race_flags ^ 0x10;
            FUN_00494590(0, 1);
            redraw_window(find_window(1));
            break;
        }
        push_window(0);
        draw_race_buttons(0, 1);
        update_race_panel(2, 1);
        pop_window();
        break;
    case 0xe:
        show_track_edit_page();
        break;
    case 0x7c:
        FUN_004a83c0();
        break;
    case 0x1d:
        if ((race_flags & 0x100) != 0) {
            stop_race_clock();
            DAT_0066d3b8 = 1;
            DAT_00638cf4 = 0;
            FUN_004b3930();
            DAT_0061b23c = 1;
        }
        else {
            start_race_clock();
            if (DAT_005caf64 == 1) {
                DAT_0061b23c = 0;
                DAT_0061b258 = 0;
                current_music = 0;
                FUN_004b3970();
            }
        }
        draw_race_buttons(0, 1);
        break;
    case 0x15:
        DAT_00661100 = DAT_00661100 - 3 > 5 ? DAT_00661100 - 3 : 5;
        update_race_panel(0x20, 1);
        break;
    case 0x16:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bf0, (int)title_buffer, 0xff);
        _f.local_9c = (int)title_buffer;
        LoadStringA(app_instance, 0x1bef, (int)text_buffer, 0xff);
        _f.local_a0 = (int)text_buffer;
        if (show_message(main_window, _f.local_a0, _f.local_9c, 1) == 1) {
            close_windows();
            if (session_type == 2) {
                FUN_0050c600();
                return;
            }
            else {
                if (session_type == 5) {
                }
            }
            if (session_type >= 5 || (race_flags & 8) != 0) {
                FUN_0050bf00();
            }
            else {
                FUN_004a2050((int)DAT_0050beb0, 0);
            }
        }
        else {
            if ((race_flags & 0x200) != 0 || session_type == 5) {
                resume_race_clock();
            }
        }
        break;
    case 0x17:
        DAT_00661100 = DAT_00661100 + 3 < 0x44 ? DAT_00661100 + 3 : 0x44;
        update_race_panel(0x20, 1);
        break;
    case 0x1a:
        DAT_0054df34 = 1;
        open_two_cars_page();
        break;
    case 0x1b:
        if (window_is_open(1) != 0) {
            DAT_0066d264 = 0;
            FUN_004f4b70(1);
        }
        else {
            FUN_004f6310();
            DAT_0066d264 = 1;
            FUN_00481050();
        }
        push_window(0);
        draw_race_buttons(0, 1);
        pop_window();
        if (network_mode != 0 && DAT_0066d264 != 0) {
        }
        break;
    case 0x21:
        FUN_0052f410();
        break;
    case 0x1f:
        show_weather_report_panel();
        break;
    case 0x23:
        FUN_0051dfa0();
        break;
    case 0x26:
    case 0x27:
    case 0x28:
        if (focus_car >= 0 && car_is_running(focus_car) != 0) {
            _f.local_24 = 0;
            _f.local_2c = *(short *)(focus_car * 0x606 + (_f.local_4 - 0x26) * 2 + DAT_00638ba8 + 0x6e);
            _f.local_28 = (mouse_x - *(int *)(DAT_00692f74 + (active_control << 6))) - 2;
            FUN_00511840(_f.local_4 - 0x26, _f.local_28);
            if (_f.local_2c != _f.local_28) {
                if (_f.local_2c > _f.local_28) {
                    _f.local_24 = 1;
                }
                FUN_00513120(_f.local_4 - 0x26, _f.local_24);
                update_race_panel(1, 1);
                if (network_mode != 0 && network_player != 0) {
                    send_race_action(0, focus_car, _f.local_4 - 0x25, _f.local_28, 0);
                }
            }
        }
        break;
    case 0x29:
    case 0x2a:
        if (DAT_00645fc6 < 2) {
            stop_race_clock();
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            _f.local_a4 = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            _f.local_a8 = (int)text_buffer;
            show_message(main_window, _f.local_a8, _f.local_a4, 0);
            if (session_type == 5 && session_started == 0) {
                break;
            }
            resume_race_clock();
            break;
        }
    case 0x2b:
    case 0x2c:
        stop_race_clock();
        if (ui_mode == 0xa) {
            _f.local_ac = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_ac = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        page_choice_1 = _f.local_ac - 0x29;
        page_context = 1;
        FUN_00532820();
        break;
    case 0x36:
        if (network_mode != 0) {
            page_choice_1 = 7;
            FUN_00532820();
        }
        else {
            show_pick_car_on_track_page();
        }
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
        _f.local_10 = active_control - (_f.local_4 - 0x37);
        *(char *)((int)((unsigned int)_f.local_4 - 0x37) + focus_car * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
        if (session_started != 0) {
            resume_race_clock();
        }
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
        if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
            return;
        }
        if (_f.local_4 >= 0x50) {
            _f.local_c = _f.local_4 - 0x50;
            _f.local_10 = active_control - _f.local_c;
            if (*(unsigned char *)(focus_car * 0x606 + _f.local_c + DAT_00638ba8 + 0x5e) == 0xff && (_f.local_c == 0 || *(unsigned char *)(focus_car * 0x606 + (int)((unsigned int)_f.local_c - 1) + DAT_00638ba8 + 0x5e) != 0xff)) {
                if (_f.local_c == 0) {
                    _f.local_30 = cars[focus_car].lap + 0xa;
                }
                else {
                    _f.local_30 = *(unsigned char *)(focus_car * 0x606 + (int)((unsigned int)_f.local_c - 1) + DAT_00638ba8 + 0x5e) + 0xa;
                }
                if (cars[focus_car].lap_target < _f.local_30) {
                    _f.local_30 = cars[focus_car].lap_target;
                }
                *(char *)(focus_car * 0x606 + _f.local_c + DAT_00638ba8 + 0x5e) = (char)_f.local_30;
            }
        }
        push_window(0);
        FUN_00516750(cars[focus_car].team);
        FUN_00484bc0(focus_car);
        update_race_panel(0x80, 1);
        store_window(0, main_window);
        pop_window();
        if (network_mode != 0 && network_player != 0) {
            send_race_action(0, focus_car, 0xb, 0, 0);
        }
        break;
    case 0x7d:
        for (_f.local_8 = 0; ((&DAT_0068ec62)[0] + 0) > _f.local_8; _f.local_8++) {
            *(short *)(DAT_0068ec6e + _f.local_8 * 0xe) >>= 1;
        }
        sprintf((int)_f.local_94, "tracks\\file%d.trd", track_number);
        save_file((int)_f.local_94, (int)DAT_006811a0, 0xf63e);
        break;
    case 0x7b:
        show_grid_editor_page();
        break;
    }
    switch (_f.local_4) {
    case 0x19:
    case 0x1c:
        if (cars[focus_car].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_b0 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.local_b4 = (int)text_buffer;
            show_message(main_window, _f.local_b4, _f.local_b0, 0);
            return;
        }
    case 0x2d:
    case 0x2e:
    case 0x2f:
        if (_f.local_4 == 0x2d && cars[focus_car].state == 0x87) {
            break;
        }
        switch (_f.local_4) {
        case 0x1c:
            page_context = 1;
            show_driver_orders_panel();
            break;
        case 0x19:
            if (cars[focus_car].state == 0x87) {
                break;
            }
            if (cars[focus_car].state == 0x82) {
                break;
            }
            if (cars[focus_car].state == 0x8e) {
                break;
            }
            if (cars[focus_car].state == 0x86 || cars[focus_car].state == 0x8d) {
                if (network_mode != 0) {
                    send_race_action(0, focus_car, 0xa, 0, 0);
                }
                else {
                    FUN_005131c0(race_team, race_seat, 1);
                }
            }
            else {
                if (cars[focus_car].pit_request == 1) {
                    cars[focus_car].pit_request = 0;
                    FUN_00511b00(8);
                    if (network_mode != 0 && network_player != 0) {
                        send_race_action(0, focus_car, 5, cars[focus_car].pit_request, 0);
                    }
                }
                else {
                    if (cars[focus_car].lap == cars[focus_car].lap_target) {
                        if ((race_flags & 8) != 0) {
                            LoadStringA(app_instance, 0x1bf2, (int)title_buffer, 0xff);
                            _f.local_b8 = (int)title_buffer;
                            LoadStringA(app_instance, 0x1bf1, (int)text_buffer, 0xff);
                            _f.local_bc = (int)text_buffer;
                            show_message(main_window, _f.local_bc, _f.local_b8, 0x30);
                        }
                        else {
                            LoadStringA(app_instance, 0x1bf4, (int)title_buffer, 0xff);
                            _f.local_c0 = (int)title_buffer;
                            LoadStringA(app_instance, 0x1bf3, (int)text_buffer, 0xff);
                            _f.local_c4 = (int)text_buffer;
                            show_message(main_window, _f.local_c4, _f.local_c0, 0x30);
                        }
                        break;
                    }
                    if (cars[focus_car].pit_request == 0) {
                        cars[focus_car].pit_request = 1;
                        FUN_00511b00(7);
                        if (network_mode != 0 && network_player != 0) {
                            send_race_action(0, focus_car, 5, cars[focus_car].pit_request, 0);
                        }
                    }
                }
            }
            break;
        case 0x2d:
        case 0x2e:
            stop_race_clock();
            if (ui_mode == 0xa) {
                _f.local_c8 = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                _f.local_c8 = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            page_choice_1 = _f.local_c8 - 0x29;
            page_context = 1;
            FUN_00532820();
            break;
        case 0x2f:
            stop_race_clock();
            page_choice_1 = 6;
            FUN_00532820();
            break;
        }
    }
    if (active_control == -2) {
        stop_race_clock();
    }
}
