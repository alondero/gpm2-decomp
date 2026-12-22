// MATCH: exact
// Oracle function at virtual address 0x00483730.

#include "course.h"
#include "control.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_0;
extern char next_session[];
extern int prefers_two_cars_page;
extern int network_player;
extern int network_mode;
extern int current_music;
extern char music_is_paused;
extern int sound_is_playing;
extern int restart_sound;
extern int DAT_00638ba8;
extern char grid_slots[];
extern short race_team;
extern int race_clock_stopped;
extern short focus_car;
extern short page_context;
extern short leader_lap;
extern unsigned char DAT_0064604e;
extern unsigned char race_speed;
extern short helicopter_view_on;
extern short car_count;
extern int DAT_0066d3b8;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern short race_seat;
extern char DAT_006811a0[];
extern int DAT_0068ec62;
extern int page_flags;
extern char page_text[];
extern int page_choice_1;
extern int mouse_x;
extern char text_buffer[];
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
extern int follow_music_options();
extern int FUN_00481810();
extern int draw_race_buttons();
extern int update_race_panel();
extern int set_pit_lap_fields();
extern int show_pick_car_on_track_page();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int put_test_cars_in_pits();
extern int draw_cars_on_track();
extern int refresh_windows();
extern int show_next_car();
extern int watch_next_team();
extern int hide_and_fade();
extern int show_grid_editor_page();
extern int FUN_004a83c0();
extern int pause_music();
extern int resume_music();
extern int close_windows();
extern int close_windows_of_kind();
extern int redraw_window();
extern int window_is_open();
extern int find_window();
extern int open_helicopter_view();
extern int open_telemetry_windows();
extern int open_positions_window();
extern int open_top_cars_window();
extern int store_window();
extern int push_window();
extern int pop_window();
extern int send_packet();
extern int end_race_session();
extern int send_out_qualifiers();
extern int set_race_slider();
extern int add_driver_message();
extern int show_weather_report_panel();
extern int draw_race_message();
extern int report_slider_change();
extern int show_pit_stops();
extern int sort_pit_laps();
extern int leave_race_page();
extern int show_driver_orders_panel();
extern int car_is_running();
extern int show_track_edit_page();
extern int open_two_cars_page();
extern int send_watched_car_out();
extern int request_race_list_page();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void race_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int control_value;
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        int control_value_2;
        int text_4;
        int title_4;
        int text_5;
        int title_5;
        int local_98;
        char name[100];
        int lap_target;
        int local_2c;
        int value;
        int change;
        int data;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int car;
        int i;
        int control_value_3;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    if (active_control >= 0) {
        _f.control_value_3 = page_controls[active_control].value;
    }
    switch (_f.control_value_3) {
    case 0x46:
        DAT_0064604e++;
        if (DAT_0064604e == 3) {
            DAT_0064604e = 0;
        }
        FUN_00481810(1);
        break;
    case 0x30:
        page_choice_1 = 9;
        request_race_list_page();
        break;
    case 1:
        if ((race_flags & 8) != 0 && cars[0].laps_since_pit > 0 && (race_flags & 0x80) != 0) {
            _f.local_14 = 0x82;
            for (_f.car = 0; car_count > _f.car; _f.car++) {
                cars[_f.car].track_position = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.car].x = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.car].y = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.car].heading = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.car].lane_target = *(short *)(grid_slots + _f.local_14 * 2);
                _f.local_14++;
                cars[_f.car].lane_offset = cars[_f.car].lane_target;
            }
            cars[2].laps_since_pit = 0;
            cars[1].laps_since_pit = cars[2].laps_since_pit;
            cars[0].laps_since_pit = cars[1].laps_since_pit;
            cars[2].laps_since_pit = 0;
            cars[1].laps_since_pit = cars[2].laps_since_pit;
            cars[0].laps_since_pit = cars[1].laps_since_pit;
            race_flags = race_flags & 0xff7f;
            put_test_cars_in_pits();
            refresh_windows();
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
        watch_next_team();
    case 6:
        if (_f.control_value_3 == 6) {
            show_next_car();
            if (network_mode != 0) {
                send_race_action(0, focus_car, 0xf, network_player, 0);
            }
        }
        set_pit_lap_fields(focus_car);
        store_window(0, main_window);
        update_race_panel(0xffff, 1);
        refresh_windows();
        draw_race_message((int)DAT_00718868);
        if ((race_flags & 0x100) == 0 && session_type == 5) {
            draw_cars_on_track(0, 1);
        }
        break;
    case 7:
        if (network_mode != 0) {
        }
        race_speed = (mouse_x - page_controls[active_control].left) + 2;
        race_speed = race_speed > 8 ? race_speed : 8;
        update_race_panel(0x20, 1);
        if (network_mode != 0 && !((_f.local_98 = ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) != 0)) {
            _f.data = 0;
            _f.local_1c = 0x6d;
            _f.local_18 = race_speed;
            send_packet(0x33, 0, 0xfe, 0, (int)&_f.data, 0xc);
        }
        break;
    case 0xa:
    case 0xb:
    case 0xc:
    case 0x10:
        switch (_f.control_value_3) {
        case 0xa:
            if (window_is_open(5) != 0) {
                close_windows_of_kind(5);
            }
            else {
                open_positions_window();
            }
            break;
        case 0xb:
            if (window_is_open(3) != 0) {
                close_windows_of_kind(3);
            }
            else {
                open_telemetry_windows();
            }
            break;
        case 0xc:
            if (window_is_open(6) != 0) {
                close_windows_of_kind(6);
            }
            else {
                open_top_cars_window();
            }
            break;
        case 0x10:
            race_flags = race_flags ^ 0x10;
            draw_cars_on_track(0, 1);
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
            race_clock_stopped = 0;
            pause_music();
            sound_is_playing = 1;
        }
        else {
            start_race_clock();
            if (music_is_paused == 1) {
                sound_is_playing = 0;
                restart_sound = 0;
                current_music = 0;
                resume_music();
            }
        }
        draw_race_buttons(0, 1);
        break;
    case 0x15:
        race_speed = race_speed - 3 > 5 ? race_speed - 3 : 5;
        update_race_panel(0x20, 1);
        break;
    case 0x16:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bf0, (int)title_buffer, 0xff);
        _f.title_5 = (int)title_buffer;
        LoadStringA(app_instance, 0x1bef, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        if (show_message(main_window, _f.text_5, _f.title_5, 1) == 1) {
            close_windows();
            if (session_type == 2) {
                send_out_qualifiers();
                return;
            }
            else {
                if (session_type == 5) {
                }
            }
            if (session_type >= 5 || (race_flags & 8) != 0) {
                end_race_session();
            }
            else {
                hide_and_fade((int)next_session, 0);
            }
        }
        else {
            if ((race_flags & 0x200) != 0 || session_type == 5) {
                resume_race_clock();
            }
        }
        break;
    case 0x17:
        race_speed = race_speed + 3 < 0x44 ? race_speed + 3 : 0x44;
        update_race_panel(0x20, 1);
        break;
    case 0x1a:
        prefers_two_cars_page = 1;
        open_two_cars_page();
        break;
    case 0x1b:
        if (window_is_open(1) != 0) {
            helicopter_view_on = 0;
            close_windows_of_kind(1);
        }
        else {
            open_helicopter_view();
            helicopter_view_on = 1;
            follow_music_options();
        }
        push_window(0);
        draw_race_buttons(0, 1);
        pop_window();
        if (network_mode != 0 && helicopter_view_on != 0) {
        }
        break;
    case 0x21:
        send_watched_car_out();
        break;
    case 0x1f:
        show_weather_report_panel();
        break;
    case 0x23:
        leave_race_page();
        break;
    case 0x26:
    case 0x27:
    case 0x28:
        if (focus_car >= 0 && car_is_running(focus_car) != 0) {
            _f.change = 0;
            _f.local_2c = *(short *)(focus_car * 0x606 + (_f.control_value_3 - 0x26) * 2 + DAT_00638ba8 + 0x6e);
            _f.value = (mouse_x - page_controls[active_control].left) - 2;
            set_race_slider(_f.control_value_3 - 0x26, _f.value);
            if (_f.local_2c != _f.value) {
                if (_f.local_2c > _f.value) {
                    _f.change = 1;
                }
                report_slider_change(_f.control_value_3 - 0x26, _f.change);
                update_race_panel(1, 1);
                if (network_mode != 0 && network_player != 0) {
                    send_race_action(0, focus_car, _f.control_value_3 - 0x25, _f.value, 0);
                }
            }
        }
        break;
    case 0x29:
    case 0x2a:
        if (leader_lap < 2) {
            stop_race_clock();
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            _f.title_4 = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            show_message(main_window, _f.text_4, _f.title_4, 0);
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
            _f.control_value_2 = panel_controls[panel_control].value;
        }
        else {
            _f.control_value_2 = page_controls[active_control].value;
        }
        page_choice_1 = _f.control_value_2 - 0x29;
        page_context = 1;
        request_race_list_page();
        break;
    case 0x36:
        if (network_mode != 0) {
            page_choice_1 = 7;
            request_race_list_page();
        }
        else {
            show_pick_car_on_track_page();
        }
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
        _f.local_10 = active_control - (_f.control_value_3 - 0x37);
        *(char *)((int)((unsigned int)_f.control_value_3 - 0x37) + focus_car * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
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
        if (_f.control_value_3 >= 0x50) {
            _f.car = _f.control_value_3 - 0x50;
            _f.local_10 = active_control - _f.car;
            if (*(unsigned char *)(focus_car * 0x606 + _f.car + DAT_00638ba8 + 0x5e) == 0xff && (_f.car == 0 || *(unsigned char *)(focus_car * 0x606 + (int)((unsigned int)_f.car - 1) + DAT_00638ba8 + 0x5e) != 0xff)) {
                if (_f.car == 0) {
                    _f.lap_target = cars[focus_car].lap + 0xa;
                }
                else {
                    _f.lap_target = *(unsigned char *)(focus_car * 0x606 + (int)((unsigned int)_f.car - 1) + DAT_00638ba8 + 0x5e) + 0xa;
                }
                if (cars[focus_car].lap_target < _f.lap_target) {
                    _f.lap_target = cars[focus_car].lap_target;
                }
                *(char *)(focus_car * 0x606 + _f.car + DAT_00638ba8 + 0x5e) = (char)_f.lap_target;
            }
        }
        push_window(0);
        sort_pit_laps(cars[focus_car].team);
        set_pit_lap_fields(focus_car);
        update_race_panel(0x80, 1);
        store_window(0, main_window);
        pop_window();
        if (network_mode != 0 && network_player != 0) {
            send_race_action(0, focus_car, 0xb, 0, 0);
        }
        break;
    case 0x7d:
        for (_f.i = 0; ((&DAT_0068ec62)[0] + 0) > _f.i; _f.i++) {
            course.pit_points[_f.i].heading >>= 1;
        }
        sprintf((int)_f.name, "tracks\\file%d.trd", track_number);
        save_file((int)_f.name, (int)DAT_006811a0, 0xf63e);
        break;
    case 0x7b:
        show_grid_editor_page();
        break;
    }
    switch (_f.control_value_3) {
    case 0x19:
    case 0x1c:
        if (cars[focus_car].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.title_3 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            show_message(main_window, _f.text_3, _f.title_3, 0);
            return;
        }
    case 0x2d:
    case 0x2e:
    case 0x2f:
        if (_f.control_value_3 == 0x2d && cars[focus_car].state == 0x87) {
            break;
        }
        switch (_f.control_value_3) {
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
                    show_pit_stops(race_team, race_seat, 1);
                }
            }
            else {
                if (cars[focus_car].pit_request == 1) {
                    cars[focus_car].pit_request = 0;
                    add_driver_message(8);
                    if (network_mode != 0 && network_player != 0) {
                        send_race_action(0, focus_car, 5, cars[focus_car].pit_request, 0);
                    }
                }
                else {
                    if (cars[focus_car].lap == cars[focus_car].lap_target) {
                        if ((race_flags & 8) != 0) {
                            LoadStringA(app_instance, 0x1bf2, (int)title_buffer, 0xff);
                            _f.title_2 = (int)title_buffer;
                            LoadStringA(app_instance, 0x1bf1, (int)text_buffer, 0xff);
                            _f.text_2 = (int)text_buffer;
                            show_message(main_window, _f.text_2, _f.title_2, 0x30);
                        }
                        else {
                            LoadStringA(app_instance, 0x1bf4, (int)title_buffer, 0xff);
                            _f.title = (int)title_buffer;
                            LoadStringA(app_instance, 0x1bf3, (int)text_buffer, 0xff);
                            _f.text = (int)text_buffer;
                            show_message(main_window, _f.text, _f.title, 0x30);
                        }
                        break;
                    }
                    if (cars[focus_car].pit_request == 0) {
                        cars[focus_car].pit_request = 1;
                        add_driver_message(7);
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
                _f.control_value = panel_controls[panel_control].value;
            }
            else {
                _f.control_value = page_controls[active_control].value;
            }
            page_choice_1 = _f.control_value - 0x29;
            page_context = 1;
            request_race_list_page();
            break;
        case 0x2f:
            stop_race_clock();
            page_choice_1 = 6;
            request_race_list_page();
            break;
        }
    }
    if (active_control == -2) {
        stop_race_clock();
    }
}
