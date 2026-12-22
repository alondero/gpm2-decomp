// MATCH: exact
// Oracle function at virtual address 0x00514fd0.

#include "control.h"
#include "car.h"

extern int DAT_0054dfa4;
extern int DAT_0054e12c;
extern int pit_stop_choice;
extern int network_player;
extern int network_mode;
extern int setup_is_for_testing;
extern char DAT_0058abc0[];
extern int DAT_00638ba8;
extern short focus_car;
extern short page_context;
extern unsigned char session_type;
extern int DAT_0067d828;
extern char session_started;
extern char page_text[];
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern char DAT_0071bfa8[];
extern char DAT_0071bfac[];
extern char DAT_0071bfb0[];
extern char DAT_0071bfb4[];
extern char DAT_0071bfb8[];
extern int show_drop_down_panel();
extern int show_message();
extern int show_message_box();
extern int draw_control();
extern int shade_control();
extern int enable_control();
extern int stop_page_key_timers();
extern int load_internals_page();
extern int load_externals_page();
extern int load_driver_aids_page();
extern int load_car_setup_page();
extern int team_car();
extern int send_packet();
extern int next_running_seat_after();
extern int open_pit_stops_page();
extern int draw_laps_to_stop();
extern int draw_driver_comments();
extern int draw_empty_pit_laps();
extern int draw_tyre_sets();
extern int leave_pit_stops_page();
extern int sort_pit_laps();
extern int pit_tyres_chosen();
extern int reset_tyre_pressure();
extern int show_pit_repair_panel();
extern int show_driver_orders_panel();
extern int add_system_menu();
extern int raise_stop_counter();
extern int pit_stop_time();
extern int record_pit_time();
extern int pit_time_to_ticks();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcpy();

void pit_stops_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        int text_4;
        int title_4;
        int text_5;
        int title_5;
        int text_6;
        int title_6;
        int text_7;
        int title_7;
        int text_8;
        int title_8;
        int title_9;
        int text_9;
        int format;
        int text_10;
        int title_10;
        int text_11;
        int title_11;
        int control;
        int local_f0;
        int local_ec;
        int lap;
        int stop_counter;
        int stop_time;
        int car;
        int local_d8;
        char text_12[200];
        int local_c;
        char local_8[2];
        short local_6;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    switch (active_control) {
    case 0:
        return;
    case 1:
        cars[page_choice_3].fuel_to_add = atoi((int)(page_text + 0x96)) - cars[page_choice_3].fuel_laps;
        _f.car = team_car(0, player_team);
        if (cars[_f.car].tyres[cars[_f.car].tyre_set].compound == 0) {
            LoadStringA(app_instance, 0x1cb6, (int)title_buffer, 0xff);
            _f.title_11 = (int)title_buffer;
            LoadStringA(app_instance, 0x92e, (int)text_buffer, 0xff);
            _f.text_11 = (int)text_buffer;
            show_message(main_window, _f.text_11, _f.title_11, 0);
            return;
        }
        _f.car = team_car(1, player_team);
        if (cars[_f.car].tyres[cars[_f.car].tyre_set].compound == 0) {
            LoadStringA(app_instance, 0x1cb6, (int)title_buffer, 0xff);
            _f.title_10 = (int)title_buffer;
            LoadStringA(app_instance, 0x92e, (int)text_buffer, 0xff);
            _f.text_10 = (int)text_buffer;
            show_message(main_window, _f.text_10, _f.title_10, 0);
            return;
        }
        *(int *)_f.local_8 = pit_stop_time(cars[page_choice_3].driver, cars[page_choice_3].tyre_set - DAT_0054dfa4 == 0 ? 0 : 1, cars[page_choice_3].fuel_to_add);
        cars[page_choice_3].stop_time = *(short *)_f.local_8;
        if (DAT_0067d828 != 0) {
            cars[page_choice_3].stop_time = (unsigned short)cars[page_choice_3].stop_time + (DAT_0054e12c * 0x64 & 0xffff);
        }
        cars[page_choice_3].fuel_laps = *(char *)(page_choice_3 * 0x606 + DAT_00638ba8 + 0x7e) + cars[page_choice_3].fuel_to_add;
        cars[page_choice_3].fuel_to_add = 0;
        sort_pit_laps(page_choice_1);
    case 0x16:
        if (active_control == 0x16) {
            memcpy((int)&cars[page_choice_3], scratch_buffer + 0x7bc0, 0x606);
        }
        LoadStringA(app_instance, 0x1cb7, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_12, _f.format, (unsigned short)cars[page_choice_3].stop_time / 0x3e8, (unsigned short)cars[page_choice_3].stop_time % 0x3e8 / 0x64);
        if (active_control == 1 && session_started != 0 && session_type == 5) {
            if (_f.local_6 != 0) {
                strcat((int)_f.text_12, (int)DAT_0071bfa8);
                LoadStringA(app_instance, _f.local_6 + 0x92f, (int)text_buffer, 0xff);
                _f.text_9 = (int)text_buffer;
                strcat((int)_f.text_12, _f.text_9);
            }
            if (active_control == 1) {
                record_pit_time(page_choice_3, *(short *)_f.local_8);
            }
            LoadStringA(app_instance, 0x1cb8, (int)text_buffer, 0xff);
            _f.title_9 = (int)text_buffer;
            show_message_box(main_window, (int)_f.text_12, _f.title_9, 0);
        }
        else {
            cars[page_choice_3].stop_time = 0;
        }
        cars[page_choice_3].stop_counter = pit_time_to_ticks((unsigned short)cars[page_choice_3].stop_time);
        cars[page_choice_3].stop_time = 0;
        raise_stop_counter(page_choice_3);
        if (network_mode != 0 && session_type == 5 && network_player != 0) {
            _f.control = active_control;
            _f.local_f0 = page_choice_3;
            _f.local_ec = *(short *)_f.local_8;
            _f.lap = cars[page_choice_3].lap;
            _f.stop_counter = cars[page_choice_3].stop_counter;
            _f.stop_time = (unsigned short)cars[page_choice_3].stop_time;
            send_packet(0x74, 0, 0xfc, 0, (int)&_f.control, 0x18);
        }
        if (network_mode != 0) {
            add_system_menu();
        }
        leave_pit_stops_page();
        return;
    case 2:
        cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
        cars[page_choice_3].fuel_to_add = 0;
        sort_pit_laps(page_choice_1);
        open_pit_stops_page(page_choice_1, next_running_seat_after(page_choice_1, page_choice_2), page_choice_2 == 0 ? 1 : 0);
        return;
    case 3:
    case 4:
    case 5:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.title_8 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.text_8 = (int)text_buffer;
            show_message(main_window, _f.text_8, _f.title_8, 0);
        }
        else {
            _f.local_c = atoi((int)(page_text + 0x96));
            if (active_control == 4) {
                _f.local_c++;
            }
            else {
                if (active_control == 5) {
                    if (session_type != 5 || session_started == 0 || cars[page_choice_3].fuel_laps < _f.local_c) {
                        if (session_type == 5 || _f.local_c != 0) {
                            _f.local_c--;
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        stop_page_key_timers();
                        active_control = 0x270f;
                        LoadStringA(app_instance, 0x1cb8, (int)title_buffer, 0xff);
                        _f.title_7 = (int)title_buffer;
                        LoadStringA(app_instance, 0x277d, (int)text_buffer, 0xff);
                        _f.text_7 = (int)text_buffer;
                        show_message(main_window, _f.text_7, _f.title_7, 0);
                    }
                }
                else {
                    if (session_type == 5 && session_started != 0 && cars[page_choice_3].fuel_laps > _f.local_c) {
                        LoadStringA(app_instance, 0x1cb8, (int)title_buffer, 0xff);
                        _f.title_6 = (int)title_buffer;
                        LoadStringA(app_instance, 0x277d, (int)text_buffer, 0xff);
                        _f.text_6 = (int)text_buffer;
                        show_message(main_window, _f.text_6, _f.title_6, 0);
                        _f.local_c = cars[page_choice_3].fuel_laps;
                        sprintf((int)(page_text + active_control * 0x32), (int)DAT_0071bfac, _f.local_c);
                        strcpy((int)(DAT_0058abc0 + active_control * 0x32 + 0x300e), (int)(page_text + active_control * 0x32));
                        draw_control(active_control, 0);
                    }
                }
            }
            _f.local_c = cars[page_choice_3].fuel_capacity < _f.local_c ? cars[page_choice_3].fuel_capacity : _f.local_c;
            sprintf((int)(page_text + 0x96), (int)DAT_0071bfb0, _f.local_c);
            draw_control(3, 0);
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.title_5 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            show_message(main_window, _f.text_5, _f.title_5, 0);
        }
        else {
            if (active_control == 0xd) {
                cars[page_choice_3].field_52c = 6;
                cars[page_choice_3].field_52d = 0;
                cars[page_choice_3].field_52e = 0x64;
                reset_tyre_pressure(page_choice_3);
            }
            if ((*(unsigned char *)((active_control - 6) * 3 + page_choice_3 * 0x606 + DAT_00638ba8 + 0x517) == 0 || *(char *)((active_control - 6) * 3 + page_choice_3 * 0x606 + DAT_00638ba8 + 0x519) == 0x64) && active_control != 0xd) {
                pit_stop_choice = active_control - 6;
                pit_tyres_chosen(2, 0xe);
                goto LAB_00515cd1;
                pit_stop_choice = active_control - 6;
                _f.car = page_controls[active_control].right;
                page_controls[active_control].right = 0x104;
                show_drop_down_panel(active_control, 0xe, (int)pit_tyres_chosen);
                page_controls[active_control].right = _f.car;
            LAB_00515cd1:
                ;
            }
            else {
                cars[page_choice_3].tyre_set = active_control - 6;
                reset_tyre_pressure(page_choice_3);
                draw_tyre_sets(1);
                draw_driver_comments(1);
            }
        }
        return;
    case 0x17:
        show_pit_repair_panel();
        return;
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.title_4 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            show_message(main_window, _f.text_4, _f.title_4, 0);
        }
        else {
            page_context = 5;
            player_team = page_choice_1;
            cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
            cars[page_choice_3].fuel_to_add = 0;
            sort_pit_laps(page_choice_1);
            switch (active_control) {
            case 0x18:
                load_internals_page();
                break;
            case 0x19:
                load_externals_page();
                break;
            case 0x1b:
                setup_is_for_testing = 0;
                load_car_setup_page();
                break;
            case 0x1a:
                load_driver_aids_page();
                break;
            }
        }
        return;
    case 0x1c:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.title_3 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            show_message(main_window, _f.text_3, _f.title_3, 0);
        }
        else {
            page_context = 5;
            focus_car = page_choice_3;
            show_driver_orders_panel();
        }
        return;
    default:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            show_message(main_window, _f.text_2, _f.title_2, 0);
        }
        else {
            if (active_control != -1) {
                if ((active_control & 1) != 0) {
                    *(char *)((active_control - 0xf >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
                }
                else {
                    _f.local_d8 = (active_control - 0xe >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e;
                    if (*(unsigned char *)(_f.local_d8) == 0xff) {
                        if (active_control < 0x10 || *(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) != 0xff) {
                            *(char *)(_f.local_d8) = (active_control - 0xe >> 1) * 0xa + 0xa;
                            if (*(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) > *(unsigned char *)(_f.local_d8)) {
                                *(char *)(_f.local_d8) = *(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) + 1;
                            }
                            sprintf((int)(page_text + (active_control + 1) * 0x32), (int)DAT_0071bfb4, *(unsigned char *)(_f.local_d8));
                            page_controls[active_control].pressed_picture = 0xc;
                            page_controls[active_control].picture = 0xd;
                            draw_control(active_control, 0);
                        }
                        else {
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            _f.title = (int)title_buffer;
                            LoadStringA(app_instance, 0x25ed, (int)text_buffer, 0xff);
                            _f.text = (int)text_buffer;
                            show_message(main_window, _f.text, _f.title, 0);
                        }
                    }
                    else {
                        if (active_control > 0x12 || *(unsigned char *)((active_control - 0xc >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) == 0xff) {
                            *(char *)(_f.local_d8) = 0xff;
                            page_controls[active_control].pressed_picture = 0xa;
                            page_controls[active_control].picture = 0xb;
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            sort_pit_laps(page_choice_1);
            for (_f.car = 0; _f.car < 4; _f.car++) {
                sprintf((int)(page_text + ((_f.car * 2 + 0xf) * 5) * 0xa), (int)DAT_0071bfb8, cars[page_choice_3].pit_lap[_f.car]);
                if (cars[page_choice_3].pit_lap[_f.car] == 0xff) {
                    shade_control(_f.car * 2 + 0xf, 0);
                }
                else {
                    enable_control(_f.car * 2 + 0xf, 0);
                }
            }
            draw_empty_pit_laps(1);
            draw_laps_to_stop(1);
            return;
        }
    }
}
