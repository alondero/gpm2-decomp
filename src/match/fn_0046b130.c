// MATCH: exact
// Oracle function at virtual address 0x0046b130.

#include "control.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern char DAT_0046d3d0[];
extern int packet_count;
extern int network_player;
extern int network_mode;
extern int setup_is_for_testing;
extern short page_context;
extern int DAT_0066d1a4;
extern int DAT_00680f60;
extern int DAT_0068118c;
extern char DAT_006909d8;
extern int page_flags;
extern char page_text[];
extern int page_event;
extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern int mouse_x;
extern int mouse_y;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern double DAT_00714078;
extern double DAT_007140a0;
extern double DAT_007140a8;
extern double DAT_007140b0;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern char DAT_00717c78[];
extern char DAT_00717c7c[];
extern char DAT_00717c80[];
extern char DAT_00717c84[];
extern char DAT_00717c88[];
extern char DAT_00717c8c[];
extern char DAT_00717c90[];
extern int advance_game();
extern int show_main_page();
extern int ready_to_race();
extern int find_driver();
extern int show_drop_down_panel();
extern int show_message();
extern int show_page_busy();
extern int draw_control();
extern int find_control();
extern int stop_page_key_timers();
extern int release_control();
extern int icon_bar_action();
extern int draw_mechanics_bar();
extern int set_default_gears();
extern int draw_gear_ratios();
extern int drag_gear_ratio();
extern int draw_tyre_pressure();
extern int draw_wing_angles();
extern int choose_next_seat();
extern int draw_chassis_weight();
extern int show_wind_tunnel_page();
extern int show_copy_plans_panel();
extern int show_staff_time_panel();
extern int show_car_report_page();
extern int return_to_car_report();
extern int fill_setup_fields();
extern int FUN_0046af70();
extern int draw_brake_balance();
extern int ideal_centre_of_gravity();
extern int send_car_setup();
extern int clear_setup_name();
extern int setup_item_changed();
extern int send_wing_angles();
extern int send_tyre_pressure();
extern int send_gear_ratios();
extern int show_research_menu_page();
extern int save_or_load();
extern int mechanics_have_work();
extern int take_mechanics_work();
extern int open_testing_page();
extern int open_pit_stops_page();
extern int open_choose_circuit_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern double atan2();
extern int atoi();
extern int sprintf();

void car_setup_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int control_value;
        int local_a4;
        int text_2;
        int title_2;
        int local_98;
        int local_94;
        int local_90;
        char local_8c[4];
        int local_88;
        char local_84[4];
        int local_80;
        char local_7c[4];
        int local_78;
        int local_74;
        int local_70;
        char local_6c[4];
        int local_68;
        char local_64[4];
        int local_60;
        char local_5c[4];
        int local_58;
        int local_54;
        int control_value_2;
        int local_4c;
        int local_48;
        int control_value_3;
        int control_value_4;
        int control_value_5;
        int text_3;
        int title_3;
        int text_4;
        int title_4;
        int control;
        int local_24;
        short local_20;
        char pad_1[2];
        int brake_balance;
        short right;
        char pad_2[2];
        int local_14;
        int local_10;
        int control_value_6;
        int local_8;
        int tyre_pressure;
    } _f;
#pragma pack(pop)

    _f.local_14 = 0;
    if (ui_mode == 0xa) {
        _f.control_value_6 = panel_controls[panel_control].value;
    }
    else {
        _f.control_value_6 = page_controls[active_control].value;
    }
    _f.local_8 = 0;
    switch (active_control) {
    case -1:
        break;
    case 0:
        if (page_context != 5 && page_context != 7) {
            advance_game(0);
        }
        return;
    case 1:
        if (page_context == 0) {
            show_main_page();
        }
        else {
            if (page_context == 5) {
                if (network_mode != 0 && network_player != 0) {
                    packet_count = 0;
                }
                open_pit_stops_page(player_team, page_choice_2, 0);
            }
            else {
                if (page_context == 7) {
                    if (setup_is_for_testing != 0) {
                        open_testing_page();
                    }
                    else {
                        return_to_car_report();
                    }
                }
                else {
                    if (page_context == 6) {
                        show_research_menu_page();
                    }
                }
            }
        }
        return;
    case 2:
        save_or_load(0x100, (int)DAT_00717c78);
        return;
    case 3:
        if (page_context == 6) {
            show_copy_plans_panel();
        }
        else {
            if (save_or_load(0x200, (int)DAT_00717c7c) == 0) {
                fill_setup_fields();
                show_page_busy(0);
                if (network_mode != 0) {
                    send_car_setup(0xfe, player_team, page_choice_2);
                }
            }
        }
        return;
    case 4:
        if (choose_next_seat(page_choice_2) != 0) {
            fill_setup_fields();
            show_page_busy(0);
        }
        return;
    case 5:
        show_copy_plans_panel();
        return;
    case 6:
        DAT_0066d1a4 = 1;
        if ((unsigned char)ready_to_race(player_team, 3) != 0) {
            open_choose_circuit_page();
        }
        return;
    case 7:
        DAT_006909d8 = 1;
        show_wind_tunnel_page();
        return;
    case 8:
        if (find_driver(player_team, page_choice_2) != 0) {
            show_car_report_page(4);
        }
        else {
            LoadStringA(app_instance, 0x3b6b, (int)title_buffer, 0xff);
            _f.title_4 = (int)title_buffer;
            LoadStringA(app_instance, 0x3b6c, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            show_message(main_window, _f.text_4, _f.title_4, 0);
        }
        return;
    default:
        icon_bar_action();
        break;
    }
    if (page_context == 6) {
        release_control();
        LoadStringA(app_instance, 0x1a05, (int)title_buffer, 0xff);
        _f.title_3 = (int)title_buffer;
        LoadStringA(app_instance, 0x1a06, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        show_message(main_window, _f.text_3, _f.title_3, 0);
    }
    else {
        unsaved_changes = 1;
        clear_setup_name(player_team, page_choice_2);
        switch (_f.control_value_6) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (ui_mode == 0xa) {
                _f.control_value_5 = panel_controls[panel_control].value;
            }
            else {
                _f.control_value_5 = page_controls[active_control].value;
            }
            if (_f.control_value_5 == 1 && chassis[page_choice_1][page_choice_2].gears < 7) {
                if (take_mechanics_work(player_team, 0x19) != 0) {
                    (chassis[page_choice_1][page_choice_2].gears)++;
                    if (chassis[page_choice_1][page_choice_2].gears == 7) {
                        release_control();
                    }
                    set_default_gears();
                    _f.local_14 = 1;
                }
                else {
                    release_control();
                }
            }
            else {
                if (ui_mode == 0xa) {
                    _f.control_value_4 = panel_controls[panel_control].value;
                }
                else {
                    _f.control_value_4 = page_controls[active_control].value;
                }
                if (_f.control_value_4 == 2 && chassis[page_choice_1][page_choice_2].gears > 4) {
                    if (take_mechanics_work(player_team, 0x19) != 0) {
                        (chassis[page_choice_1][page_choice_2].gears)--;
                        if (chassis[page_choice_1][page_choice_2].gears == 4) {
                            release_control();
                        }
                        set_default_gears();
                        _f.local_14 = 1;
                    }
                    else {
                        release_control();
                    }
                }
                else {
                    if (ui_mode == 0xa) {
                        _f.control_value_3 = panel_controls[panel_control].value;
                    }
                    else {
                        _f.control_value_3 = page_controls[active_control].value;
                    }
                    if (_f.control_value_3 == 3) {
                        if (!((_f.local_48 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0) || ((_f.local_4c = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && mechanics_have_work(player_team, 1) != 0)) {
                            drag_gear_ratio(1);
                        }
                        else {
                            release_control();
                        }
                    }
                    else {
                        if (ui_mode == 0xa) {
                            _f.control_value_2 = panel_controls[panel_control].value;
                        }
                        else {
                            _f.control_value_2 = page_controls[active_control].value;
                        }
                        if (_f.control_value_2 == 4) {
                            _f.local_10 = atoi((int)(page_text + active_control * 0x32));
                            _f.local_10 = (_f.local_10 < 7 ? _f.local_10 : 7) > 4 ? (_f.local_10 < 7 ? _f.local_10 : 7) : 4;
                            if (chassis[page_choice_1][page_choice_2].gears != _f.local_10 && take_mechanics_work(player_team, 0x19) != 0) {
                                chassis[page_choice_1][page_choice_2].gears = _f.local_10;
                                set_default_gears();
                            }
                            _f.local_14 = 1;
                        }
                    }
                }
            }
            if (_f.local_14 == 1) {
                _f.control = 0;
                _f.local_24 = 0x69 / (chassis[page_choice_1][page_choice_2].gears - 1);
                draw_gear_ratios(1);
                _f.control = find_control(4);
                sprintf((int)(page_text + _f.control * 0x32), (int)DAT_00717c80, chassis[page_choice_1][page_choice_2].gears);
                draw_control(_f.control, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 1);
                if (network_mode != 0) {
                    send_gear_ratios(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
            if (_f.control_value_6 == 0xb && chassis[page_choice_1][page_choice_2].front_wing < 0x5a) {
                if (take_mechanics_work(player_team, 1) != 0) {
                    (chassis[page_choice_1][page_choice_2].front_wing)++;
                    _f.local_8 = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (_f.control_value_6 == 0xc && chassis[page_choice_1][page_choice_2].front_wing > 0) {
                    if (take_mechanics_work(player_team, 1) != 0) {
                        (chassis[page_choice_1][page_choice_2].front_wing)--;
                        _f.local_8 = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (_f.control_value_6 == 0xd && take_mechanics_work(player_team, 1) != 0) {
                        _f.local_10 = atoi((int)(page_text + active_control * 0x32));
                        _f.local_10 = (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) > 0 ? (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) : 0;
                        chassis[page_choice_1][page_choice_2].front_wing = _f.local_10;
                        _f.local_8 = 1;
                    }
                    else {
                        if (_f.control_value_6 == 0xe) {
                            if (((_f.local_54 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                                if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * DAT_007140b0 >= DAT_007140a8) {
                                    *(int *)_f.local_64 = 0;
                                    _f.local_60 = 0x40568000;
                                }
                                else {
                                    *(double *)_f.local_64 = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * DAT_007140b0;
                                }
                                if (*(double *)_f.local_64 > DAT_00714078) {
                                    if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * DAT_007140b0 >= DAT_007140a8) {
                                        *(int *)_f.local_6c = 0;
                                        _f.local_68 = 0x40568000;
                                    }
                                    else {
                                        *(double *)_f.local_6c = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * DAT_007140b0;
                                    }
                                    _f.local_58 = _f.local_68;
                                    *(int *)_f.local_5c = *(int *)_f.local_6c;
                                }
                                else {
                                    *(int *)_f.local_5c = 0;
                                    _f.local_58 = 0;
                                }
                                chassis[page_choice_1][page_choice_2].front_wing = (int)*(double *)_f.local_5c;
                                _f.local_8 = 1;
                            }
                            else {
                                release_control();
                            }
                        }
                    }
                }
            }
            if (_f.local_8 != 0) {
                draw_wing_angles(4, 1);
                _f.local_10 = find_control(0xd);
                sprintf((int)(page_text + _f.local_10 * 0x32), (int)DAT_00717c84, chassis[page_choice_1][page_choice_2].front_wing);
                draw_control(_f.local_10, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 0);
                if (network_mode == 2 || ((_f.local_70 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0 && _f.control_value_6 == 0xe)) {
                    send_wing_angles(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x15:
        case 0x16:
        case 0x17:
            if (_f.control_value_6 == 0x15 && chassis[page_choice_1][page_choice_2].rear_wing < 0x5a) {
                if (take_mechanics_work(player_team, 1) != 0) {
                    (chassis[page_choice_1][page_choice_2].rear_wing)++;
                    _f.local_8 = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (_f.control_value_6 == 0x16 && chassis[page_choice_1][page_choice_2].rear_wing > 0) {
                    if (take_mechanics_work(player_team, 1) != 0) {
                        (chassis[page_choice_1][page_choice_2].rear_wing)--;
                        _f.local_8 = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (_f.control_value_6 == 0x17 && take_mechanics_work(player_team, 1) != 0) {
                        _f.local_10 = atoi((int)(page_text + active_control * 0x32));
                        _f.local_10 = (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) > 0 ? (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) : 0;
                        chassis[page_choice_1][page_choice_2].rear_wing = _f.local_10;
                        _f.local_8 = 1;
                    }
                }
            }
        case 0x18:
            if (_f.control_value_6 == 0x18) {
                if (((_f.local_74 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                    if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * DAT_007140b0 >= DAT_007140a8) {
                        *(int *)_f.local_84 = 0;
                        _f.local_80 = 0x40568000;
                    }
                    else {
                        *(double *)_f.local_84 = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * DAT_007140b0;
                    }
                    if (*(double *)_f.local_84 > DAT_00714078) {
                        if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * DAT_007140b0 >= DAT_007140a8) {
                            *(int *)_f.local_8c = 0;
                            _f.local_88 = 0x40568000;
                        }
                        else {
                            *(double *)_f.local_8c = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * DAT_007140b0;
                        }
                        _f.local_78 = _f.local_88;
                        *(int *)_f.local_7c = *(int *)_f.local_8c;
                    }
                    else {
                        *(int *)_f.local_7c = 0;
                        _f.local_78 = 0;
                    }
                    chassis[page_choice_1][page_choice_2].rear_wing = (int)*(double *)_f.local_7c;
                    _f.local_8 = 1;
                }
                else {
                    release_control();
                }
            }
            if (_f.local_8 != 0) {
                draw_wing_angles(4, 1);
                _f.local_10 = find_control(0x17);
                sprintf((int)(page_text + _f.local_10 * 0x32), (int)DAT_00717c88, chassis[page_choice_1][page_choice_2].rear_wing);
                draw_control(_f.local_10, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 0);
                if (network_mode == 2 || ((_f.local_90 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0 && _f.control_value_6 == 0x18)) {
                    send_wing_angles(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x1e:
        case 0x1f:
        case 0x20:
            _f.tyre_pressure = (int)(&chassis[page_choice_1][page_choice_2].tyre_pressure);
            _f.local_20 = *(short *)(_f.tyre_pressure);
            if (_f.control_value_6 == 0x1e) {
                (*(short *)(_f.tyre_pressure))--;
                if (*(short *)(_f.tyre_pressure) < -0xb4) {
                    *(short *)(_f.tyre_pressure) = *(short *)(_f.tyre_pressure) + 0x168;
                }
            }
            else {
                if (_f.control_value_6 == 0x1f) {
                    (*(short *)(_f.tyre_pressure))++;
                    if (*(short *)(_f.tyre_pressure) > 0xb4) {
                        *(short *)(_f.tyre_pressure) = *(short *)(_f.tyre_pressure) - 0x169;
                    }
                }
                else {
                    if (((_f.local_94 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                        *(short *)(_f.tyre_pressure) = (int)(atan2((double)(mouse_y - 0x12d), (double)(mouse_x - 0x1ed)) * DAT_007140a0);
                    }
                }
            }
            if (*(short *)(_f.tyre_pressure) > -0x69 && *(short *)(_f.tyre_pressure) < -0x46) {
                if (_f.local_20 < -0x69) {
                    *(short *)(_f.tyre_pressure) = 0xff97;
                }
                else {
                    if (_f.local_20 > -0x46) {
                        *(short *)(_f.tyre_pressure) = 0xffba;
                    }
                    else {
                        *(short *)(_f.tyre_pressure) = _f.local_20;
                    }
                }
            }
            draw_tyre_pressure(4, 1);
            draw_mechanics_bar(0x56, 0x3a, 1);
            setup_item_changed(page_choice_1, page_choice_2, 4);
            if (network_mode != 0 && (network_mode == 2 || ((_f.local_98 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0 && _f.control_value_6 == 0x20))) {
                send_tyre_pressure(page_choice_1, page_choice_2);
            }
            return;
        case 0x23:
        case 0x24:
        case 0x25:
            _f.brake_balance = (int)(&chassis[page_choice_1][page_choice_2].brake_balance);
            _f.local_20 = *(short *)(_f.brake_balance);
            if (_f.control_value_6 == 0x23) {
                DAT_0068118c = mouse_x - 8;
            }
            else {
                if (_f.control_value_6 == 0x25 && _f.local_20 > 0) {
                    DAT_0068118c -= 3;
                }
                else {
                    if (_f.control_value_6 == 0x24 && _f.local_20 < 0x80) {
                        DAT_0068118c += 3;
                    }
                }
            }
            DAT_0068118c = (DAT_0068118c < 0x214 ? DAT_0068118c : 0x214) > 0x1b ? (DAT_0068118c < 0x214 ? DAT_0068118c : 0x214) : 0x1b;
            _f.local_20 = (DAT_0068118c - 0x18 << 7) / 0x1fc;
            _f.local_20 = (_f.local_20 < 0x80 ? _f.local_20 : 0x80) > 0 ? (_f.local_20 < 0x80 ? _f.local_20 : 0x80) : 0;
            *(short *)(_f.brake_balance) = _f.local_20;
            draw_brake_balance(1);
            setup_item_changed(page_choice_1, page_choice_2, 3);
            if (network_mode != 0) {
                send_car_setup(0xfe, page_choice_1, page_choice_2);
            }
            return;
        case 0x28:
        case 0x29:
        case 0x2a:
            _f.local_8 = 0;
            if (_f.control_value_6 == 0x28 && chassis[page_choice_1][page_choice_2].ballast < 0x3e7) {
                if (take_mechanics_work(player_team, 5) != 0) {
                    (chassis[page_choice_1][page_choice_2].ballast)++;
                    _f.local_8 = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (_f.control_value_6 == 0x29 && chassis[page_choice_1][page_choice_2].ballast > 0) {
                    if (take_mechanics_work(player_team, 5) != 0) {
                        (chassis[page_choice_1][page_choice_2].ballast)--;
                        _f.local_8 = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (_f.control_value_6 == 0x2a && chassis[page_choice_1][page_choice_2].ballast != atoi((int)(page_text + active_control * 0x32))) {
                        _f.local_10 = atoi((int)(page_text + active_control * 0x32));
                        _f.right = abs(_f.local_10 - chassis[page_choice_1][page_choice_2].ballast);
                        if (take_mechanics_work(player_team, _f.right * 5) != 0) {
                            _f.local_8 = 1;
                            chassis[page_choice_1][page_choice_2].ballast = _f.local_10;
                        }
                        else {
                            sprintf((int)(page_text + active_control * 0x32), (int)DAT_00717c8c, chassis[page_choice_1][page_choice_2].ballast);
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            if (_f.local_8 != 0) {
                _f.local_10 = find_control(0x2a);
                sprintf((int)(page_text + _f.local_10 * 0x32), (int)DAT_00717c90, chassis[page_choice_1][page_choice_2].ballast);
                draw_control(_f.local_10, 0);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x15b, 0x19b, 1);
                draw_mechanics_bar(0x56, 0x3a, 1);
                if (chassis[page_choice_1][page_choice_2].ballast == 0) {
                    chassis[page_choice_1][page_choice_2].centre_of_gravity = ideal_centre_of_gravity(page_choice_1, page_choice_2);
                    fill_setup_fields();
                    FUN_0046af70(1);
                    setup_item_changed(page_choice_1, page_choice_2, 2);
                }
                if (network_mode != 0) {
                    send_car_setup(0xfe, page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x32:
        case 0x33:
        case 0x34:
            if (chassis[page_choice_1][page_choice_2].ballast == 0) {
                stop_page_key_timers();
                draw_control(active_control, 0);
                active_control = 0x270f;
                LoadStringA(app_instance, 0x1ef2, (int)title_buffer, 0xff);
                _f.title_2 = (int)title_buffer;
                LoadStringA(app_instance, 0x852, (int)text_buffer, 0xff);
                _f.text_2 = (int)text_buffer;
                show_message(main_window, _f.text_2, _f.title_2, 0);
            }
            else {
                if (_f.control_value_6 == 0x34) {
                    if (((_f.local_a4 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 5) != 0) || mechanics_have_work(player_team, 0) != 0) {
                        DAT_00680f60 = mouse_y - 6;
                    }
                }
                else {
                    if (take_mechanics_work(player_team, 5) != 0) {
                        if (_f.control_value_6 == 0x32) {
                            DAT_00680f60--;
                        }
                        else {
                            if (_f.control_value_6 == 0x33) {
                                DAT_00680f60++;
                            }
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                DAT_00680f60 = (DAT_00680f60 < 0x152 ? DAT_00680f60 : 0x152) > 0xce ? (DAT_00680f60 < 0x152 ? DAT_00680f60 : 0x152) : 0xce;
                chassis[page_choice_1][page_choice_2].centre_of_gravity = 0x152 - DAT_00680f60;
                FUN_0046af70(1);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 2);
                if (network_mode != 0) {
                    send_car_setup(0xfe, page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x3c:
            show_staff_time_panel(2);
            return;
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            if (mechanics_have_work(player_team, 0xa) != 0) {
                _f.right = page_controls[active_control].right;
                page_controls[active_control].right = page_controls[active_control].left + 0x5a;
                if (ui_mode == 0xa) {
                    _f.control_value = panel_controls[panel_control].value;
                }
                else {
                    _f.control_value = page_controls[active_control].value;
                }
                show_drop_down_panel(active_control, _f.control_value - 0x36, (int)DAT_0046d3d0);
                page_controls[active_control].right = _f.right;
            }
            else {
                LoadStringA(app_instance, 0x1aff, (int)title_buffer, 0xff);
                _f.title = (int)title_buffer;
                LoadStringA(app_instance, 0x1afe, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                show_message(main_window, _f.text, _f.title, 0);
            }
            return;
        }
    }
}
