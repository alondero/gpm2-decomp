// MATCH: exact
// Oracle function at virtual address 0x0046b130.

#include "control.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern char suspension_chosen[];
extern int packet_count;
extern int network_player;
extern int network_mode;
extern int setup_is_for_testing;
extern short page_context;
extern int circuit_choice_from_setup;
extern int ballast_marker_y;
extern int brake_marker_x;
extern char tunnel_opened_from_setup;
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
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern int active_control;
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
extern int draw_ballast_marker();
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
    int text_8;
    int title_m;
    int control_value_p;
    int local_7;
    int text_7;
    int title_l;
    int local_10;
    int local_6;
    int local_90;
    char local_8c[4];
    int local_5;
    char local_4[4];
    int local_35;
    char local_29[4];
    int local_3;
    int local_74;
    int local_34;
    char local_28[4];
    int local_68;
    char local_2[4];
    int local_1;
    char local_19[4];
    int local_58;
    int local_24;
    int control_value_7;
    int local_18;
    int local_17;
    int control_value_6;
    int this_control_value;
    int control_value_5;
    int text_m;
    int title_2;
    int this_text;
    int title_a;
    int control_4;
    int local_15;
    short local_20;
    int brake_balance_9;
    short right_k;
    int local_14;
    int local_9;
    int control_value;
    int local_8;
    int tyre_pressure_p;

    local_14 = 0;
    if (ui_mode == 0xa) {
        control_value = panel_controls[panel_control].value;
    }
    else {
        control_value = page_controls[active_control].value;
    }
    local_8 = 0;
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
        save_or_load(0x100, "");
        return;
    case 3:
        if (page_context == 6) {
            show_copy_plans_panel();
        }
        else {
            if (save_or_load(0x200, "") == 0) {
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
        circuit_choice_from_setup = 1;
        if ((unsigned char)ready_to_race(player_team, 3) != 0) {
            open_choose_circuit_page();
        }
        return;
    case 7:
        tunnel_opened_from_setup = 1;
        show_wind_tunnel_page();
        return;
    case 8:
        if (find_driver(player_team, page_choice_2) != 0) {
            show_car_report_page(4);
        }
        else {
            LoadStringA(app_instance, 0x3b6b, (int)title_buffer, 0xff);
            title_a = (int)title_buffer;
            LoadStringA(app_instance, 0x3b6c, (int)text_buffer, 0xff);
            this_text = (int)text_buffer;
            show_message(main_window, this_text, title_a, 0);
        }
        return;
    default:
        icon_bar_action();
        break;
    }
    if (page_context == 6) {
        release_control();
        LoadStringA(app_instance, 0x1a05, (int)title_buffer, 0xff);
        title_2 = (int)title_buffer;
        LoadStringA(app_instance, 0x1a06, (int)text_buffer, 0xff);
        text_m = (int)text_buffer;
        show_message(main_window, text_m, title_2, 0);
    }
    else {
        unsaved_changes = 1;
        clear_setup_name(player_team, page_choice_2);
        switch (control_value) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (ui_mode == 0xa) {
                control_value_5 = panel_controls[panel_control].value;
            }
            else {
                control_value_5 = page_controls[active_control].value;
            }
            if (control_value_5 == 1 && chassis[page_choice_1][page_choice_2].gears < 7) {
                if (take_mechanics_work(player_team, 0x19) != 0) {
                    (chassis[page_choice_1][page_choice_2].gears)++;
                    if (chassis[page_choice_1][page_choice_2].gears == 7) {
                        release_control();
                    }
                    set_default_gears();
                    local_14 = 1;
                }
                else {
                    release_control();
                }
            }
            else {
                if (ui_mode == 0xa) {
                    this_control_value = panel_controls[panel_control].value;
                }
                else {
                    this_control_value = page_controls[active_control].value;
                }
                if (this_control_value == 2 && chassis[page_choice_1][page_choice_2].gears > 4) {
                    if (take_mechanics_work(player_team, 0x19) != 0) {
                        (chassis[page_choice_1][page_choice_2].gears)--;
                        if (chassis[page_choice_1][page_choice_2].gears == 4) {
                            release_control();
                        }
                        set_default_gears();
                        local_14 = 1;
                    }
                    else {
                        release_control();
                    }
                }
                else {
                    if (ui_mode == 0xa) {
                        control_value_6 = panel_controls[panel_control].value;
                    }
                    else {
                        control_value_6 = page_controls[active_control].value;
                    }
                    if (control_value_6 == 3) {
                        if (!((local_17 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0) || ((local_18 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && mechanics_have_work(player_team, 1) != 0)) {
                            drag_gear_ratio(1);
                        }
                        else {
                            release_control();
                        }
                    }
                    else {
                        if (ui_mode == 0xa) {
                            control_value_7 = panel_controls[panel_control].value;
                        }
                        else {
                            control_value_7 = page_controls[active_control].value;
                        }
                        if (control_value_7 == 4) {
                            local_9 = atoi((int)(page_text + active_control * 0x32));
                            local_9 = (local_9 < 7 ? local_9 : 7) > 4 ? (local_9 < 7 ? local_9 : 7) : 4;
                            if (chassis[page_choice_1][page_choice_2].gears != local_9 && take_mechanics_work(player_team, 0x19) != 0) {
                                chassis[page_choice_1][page_choice_2].gears = local_9;
                                set_default_gears();
                            }
                            local_14 = 1;
                        }
                    }
                }
            }
            if (local_14 == 1) {
                control_4 = 0;
                local_15 = 0x69 / (chassis[page_choice_1][page_choice_2].gears - 1);
                draw_gear_ratios(1);
                control_4 = find_control(4);
                sprintf((int)(page_text + control_4 * 0x32), "%d", chassis[page_choice_1][page_choice_2].gears);
                draw_control(control_4, 0);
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
            if (control_value == 0xb && chassis[page_choice_1][page_choice_2].front_wing < 0x5a) {
                if (take_mechanics_work(player_team, 1) != 0) {
                    (chassis[page_choice_1][page_choice_2].front_wing)++;
                    local_8 = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (control_value == 0xc && chassis[page_choice_1][page_choice_2].front_wing > 0) {
                    if (take_mechanics_work(player_team, 1) != 0) {
                        (chassis[page_choice_1][page_choice_2].front_wing)--;
                        local_8 = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (control_value == 0xd && take_mechanics_work(player_team, 1) != 0) {
                        local_9 = atoi((int)(page_text + active_control * 0x32));
                        local_9 = (local_9 < 0x5a ? local_9 : 0x5a) > 0 ? (local_9 < 0x5a ? local_9 : 0x5a) : 0;
                        chassis[page_choice_1][page_choice_2].front_wing = local_9;
                        local_8 = 1;
                    }
                    else {
                        if (control_value == 0xe) {
                            if (((local_24 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                                if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0 >= 90.0) {
                                    *(int *)local_2 = 0;
                                    local_1 = 0x40568000;
                                }
                                else {
                                    *(double *)local_2 = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0;
                                }
                                if (*(double *)local_2 > 0.0) {
                                    if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0 >= 90.0) {
                                        *(int *)local_28 = 0;
                                        local_68 = 0x40568000;
                                    }
                                    else {
                                        *(double *)local_28 = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0;
                                    }
                                    local_58 = local_68;
                                    *(int *)local_19 = *(int *)local_28;
                                }
                                else {
                                    *(int *)local_19 = 0;
                                    local_58 = 0;
                                }
                                chassis[page_choice_1][page_choice_2].front_wing = (int)*(double *)local_19;
                                local_8 = 1;
                            }
                            else {
                                release_control();
                            }
                        }
                    }
                }
            }
            if (local_8 != 0) {
                draw_wing_angles(4, 1);
                local_9 = find_control(0xd);
                sprintf((int)(page_text + local_9 * 0x32), "%d", chassis[page_choice_1][page_choice_2].front_wing);
                draw_control(local_9, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 0);
                if (network_mode == 2 || ((local_34 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0 && control_value == 0xe)) {
                    send_wing_angles(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x15:
        case 0x16:
        case 0x17:
            if (control_value == 0x15 && chassis[page_choice_1][page_choice_2].rear_wing < 0x5a) {
                if (take_mechanics_work(player_team, 1) != 0) {
                    (chassis[page_choice_1][page_choice_2].rear_wing)++;
                    local_8 = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (control_value == 0x16 && chassis[page_choice_1][page_choice_2].rear_wing > 0) {
                    if (take_mechanics_work(player_team, 1) != 0) {
                        (chassis[page_choice_1][page_choice_2].rear_wing)--;
                        local_8 = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (control_value == 0x17 && take_mechanics_work(player_team, 1) != 0) {
                        local_9 = atoi((int)(page_text + active_control * 0x32));
                        local_9 = (local_9 < 0x5a ? local_9 : 0x5a) > 0 ? (local_9 < 0x5a ? local_9 : 0x5a) : 0;
                        chassis[page_choice_1][page_choice_2].rear_wing = local_9;
                        local_8 = 1;
                    }
                }
            }
        case 0x18:
            if (control_value == 0x18) {
                if (((local_74 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                    if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0 >= 90.0) {
                        *(int *)local_4 = 0;
                        local_35 = 0x40568000;
                    }
                    else {
                        *(double *)local_4 = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0;
                    }
                    if (*(double *)local_4 > 0.0) {
                        if (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0 >= 90.0) {
                            *(int *)local_8c = 0;
                            local_5 = 0x40568000;
                        }
                        else {
                            *(double *)local_8c = atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0;
                        }
                        local_3 = local_5;
                        *(int *)local_29 = *(int *)local_8c;
                    }
                    else {
                        *(int *)local_29 = 0;
                        local_3 = 0;
                    }
                    chassis[page_choice_1][page_choice_2].rear_wing = (int)*(double *)local_29;
                    local_8 = 1;
                }
                else {
                    release_control();
                }
            }
            if (local_8 != 0) {
                draw_wing_angles(4, 1);
                local_9 = find_control(0x17);
                sprintf((int)(page_text + local_9 * 0x32), "%d", chassis[page_choice_1][page_choice_2].rear_wing);
                draw_control(local_9, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 0);
                if (network_mode == 2 || ((local_90 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0 && control_value == 0x18)) {
                    send_wing_angles(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x1e:
        case 0x1f:
        case 0x20:
            tyre_pressure_p = (int)(&chassis[page_choice_1][page_choice_2].tyre_pressure);
            local_20 = *(short *)(tyre_pressure_p);
            if (control_value == 0x1e) {
                (*(short *)(tyre_pressure_p))--;
                if (*(short *)(tyre_pressure_p) < -0xb4) {
                    *(short *)(tyre_pressure_p) = *(short *)(tyre_pressure_p) + 0x168;
                }
            }
            else {
                if (control_value == 0x1f) {
                    (*(short *)(tyre_pressure_p))++;
                    if (*(short *)(tyre_pressure_p) > 0xb4) {
                        *(short *)(tyre_pressure_p) = *(short *)(tyre_pressure_p) - 0x169;
                    }
                }
                else {
                    if (((local_6 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                        *(short *)(tyre_pressure_p) = (int)(atan2((double)(mouse_y - 0x12d), (double)(mouse_x - 0x1ed)) * -57.0);
                    }
                }
            }
            if (*(short *)(tyre_pressure_p) > -0x69 && *(short *)(tyre_pressure_p) < -0x46) {
                if (local_20 < -0x69) {
                    *(short *)(tyre_pressure_p) = 0xff97;
                }
                else {
                    if (local_20 > -0x46) {
                        *(short *)(tyre_pressure_p) = 0xffba;
                    }
                    else {
                        *(short *)(tyre_pressure_p) = local_20;
                    }
                }
            }
            draw_tyre_pressure(4, 1);
            draw_mechanics_bar(0x56, 0x3a, 1);
            setup_item_changed(page_choice_1, page_choice_2, 4);
            if (network_mode != 0 && (network_mode == 2 || ((local_10 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0 && control_value == 0x20))) {
                send_tyre_pressure(page_choice_1, page_choice_2);
            }
            return;
        case 0x23:
        case 0x24:
        case 0x25:
            brake_balance_9 = (int)(&chassis[page_choice_1][page_choice_2].brake_balance);
            local_20 = *(short *)(brake_balance_9);
            if (control_value == 0x23) {
                brake_marker_x = mouse_x - 8;
            }
            else {
                if (control_value == 0x25 && local_20 > 0) {
                    brake_marker_x -= 3;
                }
                else {
                    if (control_value == 0x24 && local_20 < 0x80) {
                        brake_marker_x += 3;
                    }
                }
            }
            brake_marker_x = (brake_marker_x < 0x214 ? brake_marker_x : 0x214) > 0x1b ? (brake_marker_x < 0x214 ? brake_marker_x : 0x214) : 0x1b;
            local_20 = (brake_marker_x - 0x18 << 7) / 0x1fc;
            local_20 = (local_20 < 0x80 ? local_20 : 0x80) > 0 ? (local_20 < 0x80 ? local_20 : 0x80) : 0;
            *(short *)(brake_balance_9) = local_20;
            draw_brake_balance(1);
            setup_item_changed(page_choice_1, page_choice_2, 3);
            if (network_mode != 0) {
                send_car_setup(0xfe, page_choice_1, page_choice_2);
            }
            return;
        case 0x28:
        case 0x29:
        case 0x2a:
            local_8 = 0;
            if (control_value == 0x28 && chassis[page_choice_1][page_choice_2].ballast < 0x3e7) {
                if (take_mechanics_work(player_team, 5) != 0) {
                    (chassis[page_choice_1][page_choice_2].ballast)++;
                    local_8 = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (control_value == 0x29 && chassis[page_choice_1][page_choice_2].ballast > 0) {
                    if (take_mechanics_work(player_team, 5) != 0) {
                        (chassis[page_choice_1][page_choice_2].ballast)--;
                        local_8 = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (control_value == 0x2a && chassis[page_choice_1][page_choice_2].ballast != atoi((int)(page_text + active_control * 0x32))) {
                        local_9 = atoi((int)(page_text + active_control * 0x32));
                        right_k = abs(local_9 - chassis[page_choice_1][page_choice_2].ballast);
                        if (take_mechanics_work(player_team, right_k * 5) != 0) {
                            local_8 = 1;
                            chassis[page_choice_1][page_choice_2].ballast = local_9;
                        }
                        else {
                            sprintf((int)(page_text + active_control * 0x32), "%d", chassis[page_choice_1][page_choice_2].ballast);
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            if (local_8 != 0) {
                local_9 = find_control(0x2a);
                sprintf((int)(page_text + local_9 * 0x32), "%d", chassis[page_choice_1][page_choice_2].ballast);
                draw_control(local_9, 0);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x15b, 0x19b, 1);
                draw_mechanics_bar(0x56, 0x3a, 1);
                if (chassis[page_choice_1][page_choice_2].ballast == 0) {
                    chassis[page_choice_1][page_choice_2].centre_of_gravity = ideal_centre_of_gravity(page_choice_1, page_choice_2);
                    fill_setup_fields();
                    draw_ballast_marker(1);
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
                title_l = (int)title_buffer;
                LoadStringA(app_instance, 0x852, (int)text_buffer, 0xff);
                text_7 = (int)text_buffer;
                show_message(main_window, text_7, title_l, 0);
            }
            else {
                if (control_value == 0x34) {
                    if (((local_7 = ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) != 0 && take_mechanics_work(player_team, 5) != 0) || mechanics_have_work(player_team, 0) != 0) {
                        ballast_marker_y = mouse_y - 6;
                    }
                }
                else {
                    if (take_mechanics_work(player_team, 5) != 0) {
                        if (control_value == 0x32) {
                            ballast_marker_y--;
                        }
                        else {
                            if (control_value == 0x33) {
                                ballast_marker_y++;
                            }
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                ballast_marker_y = (ballast_marker_y < 0x152 ? ballast_marker_y : 0x152) > 0xce ? (ballast_marker_y < 0x152 ? ballast_marker_y : 0x152) : 0xce;
                chassis[page_choice_1][page_choice_2].centre_of_gravity = 0x152 - ballast_marker_y;
                draw_ballast_marker(1);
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
                right_k = page_controls[active_control].right;
                page_controls[active_control].right = page_controls[active_control].left + 0x5a;
                if (ui_mode == 0xa) {
                    control_value_p = panel_controls[panel_control].value;
                }
                else {
                    control_value_p = page_controls[active_control].value;
                }
                show_drop_down_panel(active_control, control_value_p - 0x36, (int)suspension_chosen);
                page_controls[active_control].right = right_k;
            }
            else {
                LoadStringA(app_instance, 0x1aff, (int)title_buffer, 0xff);
                title_m = (int)title_buffer;
                LoadStringA(app_instance, 0x1afe, (int)text_buffer, 0xff);
                text_8 = (int)text_buffer;
                show_message(main_window, text_8, title_m, 0);
            }
            return;
        }
    }
}
