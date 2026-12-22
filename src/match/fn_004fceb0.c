// MATCH: exact
// Oracle function at virtual address 0x004fceb0.

#include "popup.h"
#include "transport.h"
#include "network.h"
#include "sponsor.h"
#include "result.h"
#include "window.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char no_key_action[];
extern char draw_team_drivers_page[];
extern char draw_pick_driver_to_hire_panel[];
extern char draw_pick_driver_to_view_panel[];
extern char draw_recruitment_panel[];
extern char draw_formula_one_drivers_panel[];
extern char draw_link_team_selection_panel[];
extern char draw_engine_contract_page[];
extern char draw_internals_page[];
extern char draw_pick_internal_part_panel[];
extern char draw_externals_page[];
extern char draw_part_shelf_panel[];
extern char draw_car_setup_page[];
extern char draw_race_page[];
extern char draw_pick_car_on_track_page[];
extern char draw_transport_page[];
extern char draw_scrutineering_page[];
extern char draw_qualifying_times_page[];
extern char draw_personnel_summary_page[];
extern char draw_high_scores_page[];
extern char draw_news_page[];
extern char draw_spares_contract_page[];
extern char draw_tyre_contract_page[];
extern char draw_fuel_contract_page[];
extern char draw_security_contract_page[];
extern char draw_supplier_offer_panel[];
extern char draw_start_lights_page[];
extern char draw_live_results_page[];
extern char draw_two_cars_page[];
extern char DAT_0054e124;
extern char DAT_0054e125;
extern char DAT_0054e126;
extern char link_choice[];
extern char DAT_0054e6f4;
extern int DAT_0055d418;
extern char file_being_sent[];
extern int packet_count;
extern int link_window;
extern int network_player;
extern int network_players;
extern int network_mode;
extern unsigned char DAT_00589fa2;
extern int race_list_owner;
extern unsigned char DAT_00589fac;
extern int DAT_00589fc0;
extern int DAT_00589fd0;
extern int DAT_00589fd4;
extern unsigned char players_ready;
extern int DAT_005ca004;
extern int DAT_005ca00c;
extern int events_to_run;
extern char DAT_005ca180[];
extern int DAT_00638ba8;
extern short race_team;
extern char focus_car[];
extern short page_context;
extern unsigned char DAT_00645dd7;
extern unsigned char DAT_00645fd0;
extern char player_focus_cars[];
extern char lap_positions[];
extern char car_incident[];
extern char DAT_00662c80[];
extern char DAT_0066d1b4[];
extern short laps_to_run;
extern int car_out_count;
extern short race_view_on;
extern unsigned char session_type;
extern char DAT_0066dea0[];
extern char DAT_0066dea4[];
extern char DAT_0066dea8[];
extern char coverage_flags[];
extern unsigned short race_flags;
extern int coverage_queue_length;
extern char DAT_0066e540[];
extern short two_cars_view_on;
extern char session_started;
extern short race_seat;
extern int DAT_00695f00;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069cba4;
extern char fastest_pit_times[];
extern char team_names[];
extern char DAT_0069f978[];
extern char season_number;
extern char DAT_006adb2b[];
extern char stages_to_play;
extern int panel_draw;
extern char text_buffer[];
extern char player_team[];
extern char game_folder[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern short current_year;
extern int control_count;
extern int active_control;
extern int DAT_0071875c;
extern int DAT_0071b630;
extern int DAT_0071b634;
extern char DAT_0071b750[];
extern char DAT_0071b7bc[];
extern char DAT_0071b7c0[];
extern char DAT_0071b7cc[];
extern char DAT_0071b7dc[];
extern char DAT_0071b7ec[];
extern int link_is_blocked;
extern int DAT_0071be78;
struct block_18 { char bytes[18]; };
extern int show_panel();
extern int close_panel();
extern int show_main_page();
extern int load_team_logo();
extern int palette_is_black();
extern int stop_link_timer();
extern int load_backdrop();
extern int save_screen();
extern int show_career_options_page();
extern int log_players();
extern int show_link_team_selection_panel();
extern int show_area();
extern int show_message(int, int, int, short);
extern int show_page();
extern int enable_control();
extern int clear_icon_bar();
extern int load_external_part_pictures();
extern int load_internal_part_pictures();
extern int show_pick_internal_part_panel();
extern int fitted_part();
extern int show_part_shelf_panel();
extern int fill_setup_fields();
extern int start_session();
extern int open_race_page();
extern int update_race_panel();
extern int show_pick_car_on_track_page();
extern int pick_car_on_track_page_action();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int fade_to_black();
extern int announce_next_race();
extern int show_banned_teams_page();
extern int show_transport_page();
extern int show_qualifying_times_page();
extern int draw_session_times_page();
extern int save_or_load();
extern int resume_saved_session();
extern int play_commentary();
extern int change_engine();
extern int send_and_start_events();
extern int start_events();
extern int next_event();
extern int FUN_004cb710();
extern int FUN_004cb730();
extern int FUN_004cb750();
extern int receive_event();
extern int show_career_end_page();
extern int find_ended_team();
extern int end_careers();
extern int show_own_career_end();
extern int receive_tag_packet();
extern int load_high_scores();
extern int insert_high_score();
extern int add_news();
extern int show_all_news();
extern int close_windows();
extern int hide_windows();
extern int store_window();
extern int push_window();
extern int pop_window();
extern int finish_link_wait();
extern int load_team_file();
extern int tell_players_leaving();
extern int leave_network_game();
extern int send_file();
extern int send_packet();
extern int notice_is_open();
extern int show_waiting_notice();
extern int show_notice();
extern int open_notice();
extern int close_notice();
extern int wait_for_network();
extern int set_baton_times();
extern int log_link_text();
extern int no_action();
extern int set_cursor();
extern int close_waiting_notice();
extern int send_save_choice();
extern int hold_input();
extern int release_input();
extern int refresh_race_pages();
extern int send_packet_250();
extern int begin_session();
extern int show_race_order_page();
extern int show_start_lights_page();
extern int focus_on_team();
extern int show_after_session();
extern int add_race_message();
extern int show_pit_stops();
extern int show_tv_report_panel();
extern int show_race_list_page();
extern int race_list_page_action();
extern int live_results_page_action();
extern int add_system_menu();
extern int share_waiting_cars();
extern int show_two_cars_page();
extern int send_watched_car_out();
extern int record_pit_time();
extern int FUN_00530580();
extern int show_received_qualifying_times();
extern int show_received_failures();
extern int read_car_setup_bytes();
extern int send_race_panel();
extern int stop_race_list_timer();
extern int run_race_action();
extern int send_link_lobby_packet();
extern int set_window_title();
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
__declspec(dllimport) int __stdcall Sleep(int);
__declspec(dllimport) int __stdcall _hwrite(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int memcpy();
extern int memset();
extern int sprintf();
extern int strchr();
extern int strcpy();

// Below the declarations, because above them it would change the operand order.
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
#include "coverage.h"
#include "lap.h"

void receive_game_packet(int param_1, int name)
{
#pragma pack(push, 1)
    struct {
        int data;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        int kind;
        int local_3dc;
        int local_3d8;
        int local_3d4;
        int local_3d0;
        int local_3cc;
        int local_3c8;
        int local_3c4;
        int local_3c0;
        int local_3bc;
        int local_3b8;
        int local_3b4;
        int other_car;
        int buffer;
        int file;
        int buffer_5;
        int local_3a0;
        int text_18;
        char buffer_2[200];
        int local_2d0;
        char text_19[200];
        int local_204;
        int local_200;
        int data_3;
        int data_4;
        int local_1f4;
        char local_1f0[2];
        int local_1ee;
        char pad_1[14];
        unsigned char local_1dc;
        char pad_2[3];
        char local_1d8[2];
        int local_1d6;
        char pad_3[14];
        int file_2;
        char name[200];
        int data_2;
        int car;
        int buffer_3;
        int local_ec;
        int local_e8;
        int buffer_4;
        int team;
        int size;
        int local_d8;
        char other_name[200];
        int data_5;
        char local_8;
        char pad_4[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.data_2 = name;
    _f.buffer_4 = name;
    _f.buffer_3 = name;
    _f.data_5 = *(int *)(param_1 + 2);
    _f.size = *(int *)(param_1 + 6);
    _f.local_e8 = 0;
    _f.local_4 = 0;
    if ((int)file_being_sent != 0) {
        sprintf((int)_f.name, "%s\\%s", (int)game_folder, (int)file_being_sent);
    }
    refresh_race_pages();
    if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_race_page || windows[0].page_draw == (int)draw_race_page)) {
        _f.local_e8 = 1;
        if (DAT_00695f00 == (int)draw_race_page) {
            _f.local_4 = 1;
        }
    }
    switch (_f.data_5) {
    case 0:
        return;
    case 0x63:
        no_action("SM_MSG_LOAD_FILE_PROMPT");
        if (network_player != 0 && notice_is_open() == 0) {
            show_waiting_notice();
        }
        return;
    case 0x17:
        switch (*(unsigned char *)(_f.data_2)) {
        case 0:
        case 1:
        case 2:
            no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_AS_GIVEN");
        case 3:
            no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_FILE_FROM_MSG");
            *(struct block_18 *)_f.local_1d8 = *(struct block_18 *)(param_1);
            if (DAT_0054e6f4 != 0) {
                *(struct block_18 *)_f.local_1f0 = *(struct block_18 *)(param_1);
                _f.local_1ee = *(unsigned char *)(_f.data_2 + 1);
                sprintf((int)_f.other_name, "%s%s", (int)(link_choice + 0x34), _f.data_2 + 2);
                _f.local_1dc = 0x80;
                receive_game_packet((int)_f.local_1f0, (int)_f.other_name);
                if (DAT_00695f00 != (int)draw_transport_page) {
                    close_notice();
                }
                return;
            }
            else {
                _f.local_1dc = *(char *)(_f.data_2 + 2);
                sprintf((int)_f.other_name, "%s\\TempFile.Net", (int)game_folder, _f.data_2 + 2);
                if ((_f.local_1dc & 0x7f) == 0) {
                    _f.file_2 = _lcreat((int)_f.other_name, 0);
                }
                else {
                    _f.file_2 = _lopen((int)_f.other_name, 1);
                    _llseek(_f.file_2, 0, 2);
                }
                _hwrite(_f.file_2, _f.data_2 + 3, *(int *)(param_1 + 6) - 3);
                _lclose(_f.file_2);
                Sleep(0x14);
            }
            if ((char)(_f.local_1dc & 0x7f) == 3) {
                _f.team = 2;
            }
            _f.team = 3;
            if ((_f.local_1dc & 0x80) != 0) {
                no_action("LAST PART OF FILE");
                close_waiting_notice();
                switch (*(unsigned char *)(_f.data_2)) {
                case 0:
                    no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_START:get file");
                    save_or_load(0x400, (int)_f.other_name);
                    *(short *)player_team = network_player;
                    strcpy((int)(link_players[*(short *)player_team].name), (int)(team_names + teams[*(short *)player_team].name * 0x14));
                    load_team_logo();
                    resume_saved_session();
                    if (network_mode == 2) {
                        send_packet(0x82, 0, 0xfc, 0, (int)player_team, 2);
                    }
                    break;
                default:
                    _f.local_1d6 = *(unsigned char *)(_f.data_2 + 1);
                    receive_game_packet((int)_f.local_1d8, (int)_f.other_name);
                    if ((network_mode == 0x63 || network_mode == 1) && DAT_00695f00 != (int)draw_transport_page) {
                        close_notice();
                    }
                }
            }
            break;
        }
        return;
    case 0x62:
        no_action("SM_MSG_LOAD_START_FILE");
        save_or_load(0x400, _f.data_2);
        *(short *)player_team = network_player;
        strcpy((int)(link_players[*(short *)player_team].name), (int)(team_names + teams[*(short *)player_team].name * 0x14));
        DAT_00589fd4 = 0;
        load_team_logo();
        resume_saved_session();
        clear_icon_bar();
        log_players();
        send_packet(0x82, 0, 0xfc, 0, (int)player_team, 2);
        return;
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x82:
        switch (_f.data_5) {
        case 0x79:
            no_action("SM_MSG_LOADED_GAME");
            break;
        case 0x82:
            no_action((int)DAT_0071b750);
            break;
        case 0x7a:
            no_action("SM_MSG_LOADED_GAME_MODAL");
            break;
        case 0x7b:
            no_action("SM_MSG_LOADED_GAME_QUEUE");
            break;
        case 0x7c:
            no_action("SM_MSG_LOADED_GAME_TYPE");
            break;
        }
        players_ready++;
        if (players_ready == network_players) {
            send_packet_250();
            close_notice();
            switch (_f.data_5) {
            case 0x79:
                send_save_choice(0xfe, 2, 0, 0);
                break;
            case 0x7a:
            case 0x82:
                send_link_lobby_packet();
                break;
            case 0x7b:
                send_packet(0x7e, 0, 0xfe, 0, (int)player_team, 2);
                close_notice();
                *(short *)player_team = network_player;
                load_team_logo();
                next_event();
                break;
            case 0x7c:
                send_packet(0x7d, 0, 0xfb, 0, _f.data_2, 1);
                close_notice();
                break;
            }
            if (network_mode != 0 && network_mode == 2 && session_type != 0 && two_cars_view_on != 0) {
                start_race_clock();
            }
        }
        return;
    case 0x83:
        DAT_00589fac = 1;
        send_packet(0x84, 0, 0xfd, 0, _f.data_2, 2);
        return;
    case 0x84:
        if (network_player != 0) {
            if (*(unsigned char *)(_f.data_2) == network_player && *(unsigned char *)(_f.data_2 + 1) == 1) {
                send_packet(0x86, 0, 0xfc, 0, _f.data_2, 2);
            }
            else {
                send_packet(0x85, 0, 0xfc, 0, _f.data_2, 2);
            }
            if (*(unsigned char *)(_f.data_2) != network_player) {
                if (*(unsigned char *)(_f.data_2) != 0) {
                    LoadStringA(app_instance, 0x3b50, (int)text_buffer, 0xff);
                    _f.text_17 = (int)text_buffer;
                    show_message(main_window, _f.text_17, "Grand Prix Manager 2", 0);
                }
                else {
                    LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
                    _f.text_16 = (int)text_buffer;
                    show_message(main_window, _f.text_16, "Grand Prix Manager 2", 0);
                }
            }
        }
        return;
    case 0x85:
    case 0x86:
        DAT_00589fac++;
        if (DAT_00589fac == network_players) {
            leave_network_game();
            if (*(unsigned char *)(_f.data_2) != network_player) {
                if (*(unsigned char *)(_f.data_2) != 0) {
                    LoadStringA(app_instance, 0x3b50, (int)text_buffer, 0xff);
                    _f.text_15 = (int)text_buffer;
                    show_message(main_window, _f.text_15, "Grand Prix Manager 2", 0);
                }
                else {
                    LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
                    _f.text_14 = (int)text_buffer;
                    show_message(main_window, _f.text_14, "Grand Prix Manager 2", 0);
                }
            }
            if (*(unsigned char *)(_f.data_2) == network_player && *(unsigned char *)(_f.data_2 + 1) != 0) {
                DestroyWindow(main_window);
            }
            else {
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
            }
        }
        return;
    case 0x7d:
        finish_link_wait(*(unsigned char *)(_f.data_2));
        return;
    case 0x5e:
        if (panel_draw == (int)draw_link_team_selection_panel) {
            _f.local_1f4 = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            if (((&network_player)[0] + 0) != _f.local_1f4) {
                DAT_0069cba4 = *(char *)(_f.buffer_4);
                show_panel(0);
            }
        }
        return;
    case 0x5f:
        if (*(int *)(_f.buffer_4) == 0x64) {
            close_notice();
            DAT_0055d418 = 0;
            show_link_team_selection_panel();
        }
        else {
            if (*(int *)(_f.buffer_4) == 0xc8) {
            }
            else {
                if (((&network_player)[0] + 0) == *(int *)(_f.buffer_4)) {
                    _f.data_4 = 0xc8;
                    send_packet(0x5f, 0, 0xfe, 0, (int)&_f.data_4, 4);
                }
                else {
                    _f.data_3 = 0x64;
                    send_packet(0x5f, 0, 0xfe, 0, (int)&_f.data_3, 4);
                    close_notice();
                    DAT_0055d418 = 0;
                    show_link_team_selection_panel();
                }
            }
        }
        return;
    case 0x61:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        for (_f.car = 0; _f.car < _f.team; _f.car++) {
            _f.local_d8 = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[_f.local_d8].qualifying_minutes = 0x270f;
            cars[_f.local_d8].best_lap_is_new = 0;
            cars[_f.local_d8].grid_slot = _f.car;
            cars[_f.local_d8].status = 2;
        }
        if (DAT_00695f00 == (int)draw_qualifying_times_page) {
            draw_session_times_page();
            show_area(0, 0, 0x280, 0x1cc);
        }
        return;
    case 0x60:
        _f.local_2d0 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.local_200 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.local_204 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        close_notice();
        switch (_f.local_2d0) {
        case 1:
            LoadStringA(app_instance, 0x3b5d, (int)text_buffer, 0xff);
            _f.text_13 = (int)text_buffer;
            strcpy((int)_f.text_19, _f.text_13);
            break;
        case 2:
            LoadStringA(app_instance, 0x3b5e, (int)text_buffer, 0xff);
            _f.text_12 = (int)text_buffer;
            strcpy((int)_f.text_19, _f.text_12);
            break;
        case 0xa:
            break;
        case 0xb:
            break;
        case 0xc:
            break;
        case 0xd:
            break;
        }
        show_message(main_window, (int)_f.text_19, "Grand Prix Manager 2", 0);
        return;
    case 0x7e:
        set_cursor(0x7f00);
        close_notice();
        send_and_start_events();
        return;
    case 0x16:
        network_player = *(unsigned char *)(param_1 + 0xe);
        network_players = (unsigned int)*(unsigned short *)(param_1 + 0xe) >> 8 & 0xff;
        network_mode = 2;
        link_players[network_player].is_host = 0;
        link_players[network_player].number = *(unsigned char *)(param_1 + 0xe);
        return;
    case 0x67:
        _f.text_18 = _f.data_2;
        LoadStringA(app_instance, 0x3b93, (int)text_buffer, 0xff);
        _f.text_11 = (int)text_buffer;
        log_link_text(_f.text_11);
        for (_f.car = 0; ((&network_players)[0] + 0) > _f.car; _f.car++) {
            log_link_text(_f.text_18);
            _f.text_18 = strchr(_f.text_18, 0) + 1;
        }
        memset((int)_f.buffer_2, 0x2d, 0xc6);
        log_link_text((int)_f.buffer_2);
        return;
    case 0xc:
        if (*(unsigned char *)(param_1) != 0) {
            switch (*(int *)(param_1 + 0xe)) {
            case 0x86:
                stop_link_timer();
                leave_network_game();
                DestroyWindow(link_window);
                break;
            case 0x85:
                stop_link_timer();
                leave_network_game();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0x15:
                leave_network_game();
                DestroyWindow(link_window);
                break;
            case 0x14:
                leave_network_game();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0x13:
                stop_link_timer();
                hold_input();
                wait_for_network(0xbb8);
                link_is_blocked = 0;
                leave_network_game();
                wait_for_network(0x7d0);
                DestroyWindow(main_window);
                break;
            case 0xf:
                leave_network_game();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0xe:
                leave_network_game();
                DestroyWindow(link_window);
                break;
            case 0x12:
                leave_network_game();
                break;
            case 0x5f:
                break;
            case 0x6e:
            case 0x73:
            case 0x81:
                leave_network_game();
                break;
            case 0x70:
                if (network_player == 0) {
                    close_notice();
                    if (find_ended_team() != -1) {
                        end_careers();
                    }
                    else {
                        announce_next_race();
                    }
                }
                break;
            }
        }
        return;
    case 0x46:
        close_notice();
        save_or_load(0x400, (int)_f.name);
        *(short *)player_team = network_player;
        load_team_logo();
        show_main_page();
        return;
    case 0x48:
        memcpy((int)(&teams[*(unsigned char *)(_f.data_2)].contracts[*(unsigned char *)(_f.data_2 + 1)]), _f.data_2 + 2, 4);
        if (ui_mode == 0xb) {
            if (DAT_00695f00 == (int)draw_personnel_summary_page) {
                show_page(0);
            }
        }
        else {
            if (ui_mode == 0xa && panel_draw == (int)draw_recruitment_panel) {
                show_panel(0);
            }
        }
        return;
    case 0x4a:
        memcpy((int)(&teams[*(unsigned char *)(_f.data_2)].contracts[*(unsigned char *)(_f.data_2 + 1)]), _f.data_2 + 2, 0x34);
    case 0x4b:
        if (_f.data_5 == 0x4b) {
            memcpy((int)(&drivers[*(unsigned char *)(_f.data_2)]), _f.data_2 + 2, 0x34);
        }
        if (ui_mode == 0xb) {
            if (DAT_00695f00 == (int)draw_personnel_summary_page || DAT_00695f00 == (int)draw_team_drivers_page) {
                show_page(0);
            }
        }
        else {
            if (ui_mode == 0xa && (panel_draw == (int)draw_pick_driver_to_hire_panel || panel_draw == (int)draw_formula_one_drivers_panel || panel_draw == (int)draw_pick_driver_to_view_panel)) {
                show_panel(0);
            }
        }
        return;
    case 0x4e:
        memcpy((int)(&sponsors[*(unsigned char *)(_f.data_2)]), _f.data_2 + 2, 0x1a);
        return;
    case 0x4c:
    case 0x8a:
        if (_f.local_e8 != 0 && DAT_0071b630 == 0) {
            _f.local_3a0 = 0;
            if (_f.local_4 == 0 && push_window(0) != -1) {
                _f.local_3a0 = 1;
            }
            FUN_00530580(_f.data_2);
            if (_f.local_3a0 != 0) {
                pop_window();
            }
        }
        return;
    case 0xf:
    case 0x73:
        LoadStringA(app_instance, 0x3b1d, (int)text_buffer, 0xff);
        _f.text_10 = (int)text_buffer;
        show_message(main_window, _f.text_10, "Grand Prix Manager 2", 0);
        tell_players_leaving();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case 0x14:
    case 0x15:
        LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        show_message(main_window, _f.text_9, "Grand Prix Manager 2", 0);
        leave_network_game();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case 0x12:
    case 0x13:
        _f.team = *(int *)(param_1 + 0xa);
        { goto LAB_004fe386; }
        goto LAB_004fe386;
    LAB_004fe386:
        ;
        if (network_player == 0) {
            LoadStringA(app_instance, 0x3b50, (int)text_buffer, 0xff);
            _f.text_8 = (int)text_buffer;
            show_message(main_window, _f.text_8, "Grand Prix Manager 2", 0);
        }
        else {
            LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
            _f.text_7 = (int)text_buffer;
            show_message(main_window, _f.text_7, "Grand Prix Manager 2", 0);
        }
        leave_network_game();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case 0x10:
        if (network_mode == 0x63 || network_mode == 1) {
            load_team_file((int)_f.name);
        }
        else {
            load_team_file(_f.data_2);
        }
        DAT_00589fd0++;
        if (network_players <= DAT_00589fd0) {
            wait_for_network(0x5dc);
            send_link_lobby_packet();
            close_notice();
            if (save_or_load(DAT_00589fc0, (int)DAT_0071b7bc) == 0) {
                send_save_choice(0xfd, 1, 0, 0);
            }
            wait_for_network(0x1f4);
        }
        return;
    case 0x40:
        if (network_player != 0) {
            if (network_mode == 0x63 || network_mode == 1) {
                _f.file = _lopen((int)_f.name, 0);
                _lread(_f.file, (int)&_f.buffer_5, 4);
                _lread(_f.file, (int)DAT_005ca180, 0xdc0);
                _lclose(_f.file);
            }
            else {
                _f.buffer = name;
                _f.buffer_5 = *(int *)(_f.buffer);
                _f.buffer += 4;
                memcpy((int)DAT_005ca180, _f.buffer, 0xdc0);
            }
            events_to_run = _f.buffer_5;
        }
        else {
            start_events();
        }
        close_notice();
        return;
    case 0x41:
        if (network_player != 0) {
            if (network_mode == 0x63 || network_mode == 1) {
                strcpy((int)_f.other_name, (int)_f.name);
            }
            else {
                strcpy((int)_f.other_name, _f.data_2);
            }
            save_or_load(0x400, (int)_f.other_name);
            *(short *)player_team = network_player;
            load_team_logo();
            players_ready = 0;
            release_input();
            if (network_mode == 2) {
                send_packet(0x7b, 0, 0xfc, 0, (int)player_team, 2);
            }
            else {
                set_cursor(0x7f00);
                close_notice();
                wait_for_network(0x1f4);
                send_and_start_events();
            }
        }
        else {
            if (network_mode == 2) {
                players_ready = 1;
            }
            else {
                *(short *)player_team = network_player;
                load_team_logo();
                next_event();
            }
        }
        return;
    case 0x65:
        _f.data_2++;
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.car = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        teams[_f.team].line_progress[_f.car] = *(char *)(_f.data_2);
        _f.data_2++;
        return;
    case 0x66:
        _f.local_ec = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        for (_f.car = 0; _f.car < 0x10; _f.car++) {
            teams[(&_f.team)[0]].part_owned[_f.local_d8][_f.car] = *(char *)(_f.data_2);
            _f.data_2++;
        }
        if (_f.local_ec == 0 && ui_mode == 0xa && ((&page_choice_3)[0] + 0) == _f.local_d8) {
            if (panel_draw == (int)draw_pick_internal_part_panel) {
                close_panel(4);
                show_pick_internal_part_panel(page_choice_3);
            }
            else {
                if (panel_draw == (int)draw_part_shelf_panel) {
                    close_panel(4);
                    show_part_shelf_panel();
                }
            }
        }
        if (_f.local_ec == 0 && *(short *)player_team == _f.team) {
            LoadStringA(app_instance, 0x3b85, (int)text_buffer, 0xff);
            _f.text_6 = (int)text_buffer;
            show_message(main_window, _f.text_6, "Grand Prix Manager 2", 0);
        }
        return;
    case 0x11:
    case 0x20:
    case 0x58:
    case 0x59:
    case 0x6f:
    case 0x70:
        if (network_mode == 0x63 || network_mode == 1) {
            strcpy((int)_f.other_name, (int)_f.name);
        }
        else {
            strcpy((int)_f.other_name, _f.data_2);
        }
        save_or_load(0x400, (int)_f.other_name);
        if (network_mode == 2) {
            players_ready = 0;
            LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            open_notice(_f.text_5, 1, 0);
            send_packet(0x7c, 0, 0xfc, 0, (int)&_f.data_5, 4);
        }
        else {
            finish_link_wait(_f.data_5);
        }
        return;
    case 0x21:
        if (network_mode == 0x63 || network_mode == 1) {
            load_team_file((int)_f.name);
        }
        else {
            load_team_file(_f.data_2);
        }
        return;
    case 0x4f:
        if (*(int *)(param_1 + 0xa) != 0) {
            if (network_mode == 0x63 || network_mode == 1) {
                load_team_file((int)_f.name);
            }
            else {
                load_team_file(_f.data_2);
            }
        }
        DAT_00645dd7++;
        if (DAT_00645dd7 >= network_players) {
            for (_f.car = 0; ((&network_players)[0] + 0) > _f.car; _f.car++) {
                focus_on_team(_f.car);
                *(char *)(player_focus_cars + _f.car) = *(char *)focus_car;
            }
            send_packet(0x18, 0, 0xfb, 0, (int)player_team, 2);
        }
        return;
    case 0x1b:
        stages_to_play = *(char *)(name);
        return;
    case 0x18:
        set_baton_times(0x5a, 0xa);
        close_notice();
        start_session(4);
        return;
    case 0x1d:
        if (DAT_0071b630 != 0) {
            return;
        }
        if (*(int *)(_f.buffer_4) != 7) {
            close_notice();
        }
        if (DAT_0071be78 != 0 && *(int *)(_f.buffer_4) != 6) {
            return;
        }
        DAT_0071be78 = 0;
        if (network_player == 0) {
            stop_race_clock();
        }
        switch (*(int *)(_f.buffer_4)) {
        case 0:
            if (_f.local_e8 == 0 && two_cars_view_on == 0 && (int)&cars[0] != 0) {
                _f.team = network_player * 3;
                _f.buffer_4 += 4;
                cars[_f.team].position = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                cars[_f.team + 1].position = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                cars[_f.team + 2].position = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                session_type = *(char *)(_f.buffer_4);
                open_race_page();
            }
            break;
        case 1:
            close_windows();
            show_race_order_page();
            break;
        case 8:
            close_windows();
            race_view_on = 0;
            if (palette_is_black() != 0) {
                fade_to_black((int)no_key_action);
            }
            show_qualifying_times_page(1);
            break;
        case 4:
            close_windows();
            _f.buffer_4 += 4;
            _f.team = *(int *)(_f.buffer_4);
            if (session_type <= _f.team) {
                session_type = (char)_f.team;
                show_start_lights_page();
            }
            break;
        case 2:
            _f.buffer_4 += 4;
            session_started = *(char *)(_f.buffer_4);
            _f.buffer_4 += 4;
            _f.team = *(int *)(_f.buffer_4);
            if (session_type <= _f.team) {
                DAT_0071be78 = 1;
                session_type = (char)_f.team;
                _f.buffer_4 += 4;
                DAT_0054e124 = *(char *)(_f.buffer_4);
                _f.buffer_4 += 4;
                DAT_0054e125 = *(char *)(_f.buffer_4);
                _f.buffer_4 += 4;
                DAT_0054e126 = *(char *)(_f.buffer_4);
                _f.buffer_4 += 4;
                _f.team = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                _f.local_d8 = *(int *)(_f.buffer_4);
                if ((race_flags & 0x10) != 0) {
                    _f.buffer_4 += 4;
                    race_flags = *(int *)(_f.buffer_4) | 0x10;
                }
                else {
                    _f.buffer_4 += 4;
                    race_flags = *(int *)(_f.buffer_4);
                    race_flags = race_flags & 0xffef;
                }
                _f.buffer_4 += 4;
                DAT_0071875c = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                *(short *)(network_player * 0x1212 + DAT_00638ba8 + 6) = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                *(short *)((network_player * 3 + 1) * 0x606 + DAT_00638ba8 + 6) = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                *(short *)((network_player * 3 + 2) * 0x606 + DAT_00638ba8 + 6) = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                *(char *)(network_player * 0x1212 + DAT_00638ba8 + 0x21) = *(char *)(_f.buffer_4);
                _f.buffer_4 += 4;
                *(char *)((network_player * 3 + 1) * 0x606 + DAT_00638ba8 + 0x21) = *(char *)(_f.buffer_4);
                _f.buffer_4 += 4;
                *(char *)((network_player * 3 + 2) * 0x606 + DAT_00638ba8 + 0x21) = *(char *)(_f.buffer_4);
                hide_windows();
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                show_pit_stops(network_player, _f.team, _f.local_d8);
            }
            break;
        case 3:
            if (DAT_00695f00 == (int)draw_scrutineering_page) {
                break;
            }
            close_windows();
            _f.buffer_4 += 4;
            race_finishers[0].car = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            race_finishers[1].car = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            race_finishers[2].car = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            fade_to_black((int)no_key_action);
            show_after_session();
            break;
        case 0xa:
            _f.buffer_4 += 4;
            if (((&network_player)[0] + 0) != *(int *)(_f.buffer_4)) {
                LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
                _f.text_4 = (int)text_buffer;
                show_notice(_f.text_4, 1, 0);
            }
            if (network_player == 0 && _f.local_e8 != 0) {
                stop_race_clock();
            }
            break;
        case 5:
            _f.buffer_4 += 4;
            if (((&network_player)[0] + 0) != *(int *)(_f.buffer_4)) {
                LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                show_notice(_f.text_3, 1, 0);
            }
            else {
                if (network_player != 0) {
                    LoadStringA(app_instance, 0x3b25, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    show_notice(_f.text_2, 1, 0);
                }
            }
            if (network_player == 0 && _f.local_e8 != 0) {
                stop_race_clock();
            }
            break;
        case 6:
            if (network_player == 0 && (_f.local_e8 != 0 || DAT_00695f00 == (int)draw_two_cars_page || windows[0].page_draw == (int)draw_two_cars_page)) {
                resume_race_clock();
            }
            break;
        case 7:
            _f.buffer_4 += 4;
            _f.team = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            _f.local_d8 = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            send_race_panel(*(int *)(param_1 + 0xa), _f.team, _f.local_d8);
            break;
        case 9:
            if (network_player == 0) {
                stop_race_clock();
            }
            LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_notice(_f.text, 1, 0);
            break;
        case 0xc:
            show_banned_teams_page();
            break;
        case 0xb:
            show_transport_page();
            break;
        }
        if (DAT_00695f00 == (int)draw_session_times_page && race_view_on == 0) {
            start_race_clock();
        }
        return;
    case 0x1e:
        _f.other_car = (int)&cars[*(unsigned char *)(_f.data_2)];
        _f.data_2++;
        read_car_setup_bytes(_f.other_car, _f.data_2);
        return;
    case 0x50:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.car = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        switch (_f.local_d8) {
        case 1:
            teams[_f.team].tyre_supplier = (char)_f.car;
            teams[_f.team].tyre_races_left = *(char *)(_f.data_2);
            teams[_f.team].tyre_races = teams[_f.team].tyre_races_left;
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_tyre_contract_page) {
                show_page(0);
            }
            break;
        case 2:
            teams[_f.team].fuel_supplier = (char)_f.car;
            teams[_f.team].fuel_races_left = *(char *)(_f.data_2);
            teams[_f.team].fuel_races = teams[_f.team].fuel_races_left;
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_fuel_contract_page) {
                show_page(0);
            }
            break;
        case 3:
            teams[_f.team].parts_supplier = (char)_f.car;
            teams[_f.team].parts_races_left = *(char *)(_f.data_2);
            teams[_f.team].parts_races = teams[_f.team].parts_races_left;
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_spares_contract_page) {
                show_page(0);
            }
            break;
        case 4:
            teams[_f.team].security_adviser = (char)_f.car;
            if (_f.car != 5 && *(unsigned char *)(_f.data_2) != 0) {
                teams[_f.team].security_races_left = *(char *)(_f.data_2);
                teams[_f.team].security_races = teams[_f.team].security_races_left;
            }
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_security_contract_page) {
                show_page(0);
            }
            break;
        case 5:
            change_engine(_f.team, _f.car);
            break;
        case 9:
            teams[_f.team].engine_races_left = (char)_f.car;
            if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_personnel_summary_page || DAT_00695f00 == (int)draw_engine_contract_page)) {
                show_page(0);
            }
            break;
        case 8:
            teams[_f.team].engine_seasons = 1;
            teams[_f.team].engine = (char)_f.car;
            if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_personnel_summary_page || DAT_00695f00 == (int)draw_engine_contract_page)) {
                show_page(0);
            }
            break;
        case 6:
            for (_f.car = 0; _f.car < 0x4e; _f.car++) {
                _f.team = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                drivers[_f.car].seat = _f.team & 3;
                drivers[_f.car].team = _f.team >> 2;
            }
            if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_team_drivers_page || DAT_00695f00 == (int)draw_personnel_summary_page)) {
                show_page(0);
            }
            else {
                if (ui_mode == 0xa) {
                    if (panel_draw != (int)draw_pick_driver_to_view_panel && panel_draw != (int)draw_formula_one_drivers_panel) {
                    }
                    show_panel(0);
                }
            }
            break;
        }
        if (ui_mode == 0xa && panel_draw == (int)draw_supplier_offer_panel && _f.team != 5) {
            show_panel(0);
        }
        return;
    case 0x74:
        _f.car = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.team = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.local_d8 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        if (_f.car == 1) {
            record_pit_time(_f.team, _f.local_d8);
        }
        cars[_f.team].lap = *(char *)(_f.buffer_4);
        _f.buffer_4 += 4;
        cars[_f.team].stop_counter = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        cars[_f.team].stop_time = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        return;
    case 0x1a:
        if (palette_is_black() != 0) {
            _f.team = 1;
            fade_to_black((int)no_key_action);
        }
        else {
            _f.team = 0;
        }
        if (DAT_00695f00 != (int)draw_qualifying_times_page) {
            DAT_00695f00 = (int)draw_qualifying_times_page;
            control_count = 0;
        }
        show_received_qualifying_times(name);
        add_system_menu();
        if (_f.team != 0) {
            load_backdrop((int)DAT_0071b7c0, 0x104);
        }
        return;
    case 0x1c:
        show_received_failures(name);
        return;
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
        _f.local_3b4 = *(short *)focus_car;
        stop_race_list_timer();
        close_notice();
        race_list_owner = *(char *)(_f.data_2);
        _f.data_2++;
        if (_f.data_5 == 0x2d) {
            _f.data_2++;
        }
        else {
            *(short *)focus_car = *(unsigned char *)(_f.data_2);
            _f.data_2++;
        }
        switch (_f.data_5) {
        case 0x22:
            laps_to_run = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            _f.data_2++;
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                cars[_f.car].status = *(char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].laps = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].minutes = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].seconds = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].fraction = *(unsigned char *)(_f.data_2) << 8;
                _f.data_2++;
                race_times[_f.car].fraction = race_times[_f.car].fraction + *(unsigned char *)(_f.data_2);
                _f.data_2++;
            }
            break;
        case 0x23:
            laps_to_run = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            _f.data_2++;
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                cars[_f.car].status = *(char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].state = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].lap = *(char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].laps = cars[_f.car].lap;
                *(char *)(car_incident + _f.car) = *(char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].minutes = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].seconds = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].fraction = *(unsigned char *)(_f.data_2) << 8;
                _f.data_2++;
                race_times[_f.car].fraction = race_times[_f.car].fraction + *(unsigned char *)(_f.data_2);
                _f.data_2++;
                race_times[_f.car].team = cars[_f.car].team;
                race_times[_f.car].driver = cars[_f.car].driver;
            }
            break;
        case 0x24:
            _f.local_8 = *(char *)(_f.data_2);
            break;
        case 0x25:
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                cars[_f.car].status = *(char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].best_lap_number = *(char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].lap = *(char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].best_minutes = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].best_seconds = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].best_fraction = *(unsigned char *)(_f.data_2) << 8;
                _f.data_2++;
                cars[_f.car].best_fraction = cars[_f.car].best_fraction + *(unsigned char *)(_f.data_2);
                _f.data_2++;
                if (cars[_f.car].best_fraction == 0x270f) {
                    cars[_f.car].best_seconds = 0x270f;
                    cars[_f.car].best_minutes = cars[_f.car].best_seconds;
                }
            }
            break;
        case 0x26:
        case 0x2d:
            cars[*(short *)focus_car].lap = *(char *)(_f.data_2);
            _f.data_2++;
            memcpy((int)(lap_times[*(short *)focus_car]), _f.data_2, _f.size - 3);
            if (_f.data_5 == 0x2d) {
                _f.local_3b8 = page_choice_1;
                page_choice_1 = *(short *)focus_car;
                show_page(0);
                set_cursor(0x7f00);
                page_choice_1 = _f.local_3b8;
                return;
            }
            break;
        case 0x27:
            cars[*(short *)focus_car].lap = *(char *)(_f.data_2);
            _f.data_2++;
            memcpy((int)(lap_positions + *(short *)focus_car * 0x5a), _f.data_2, _f.size - 3);
            break;
        case 0x28:
            *(short *)focus_car = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].status = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].fuel_laps = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].lap_target = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].lap = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].race_hours = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].race_minutes = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].race_fraction = *(unsigned char *)(_f.data_2) << 8;
            _f.data_2++;
            cars[*(short *)focus_car].race_fraction = cars[*(short *)focus_car].race_fraction + *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].pit_lap[0] = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].pit_lap[1] = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].pit_lap[2] = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].pit_lap[3] = *(char *)(_f.data_2);
            _f.data_2++;
            *(char *)(car_incident + *(short *)focus_car) = *(char *)(_f.data_2);
            _f.data_2++;
            cars[*(short *)focus_car].team = *(short *)focus_car / 3;
            cars[*(short *)focus_car].seat = *(short *)focus_car % 3;
            memcpy((int)(chassis[cars[*(short *)focus_car].team][cars[*(short *)focus_car].seat].condition), _f.data_2, 0x28);
            break;
        case 0x2a:
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                cars[_f.car].state = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].position = *(unsigned char *)(_f.data_2);
                _f.data_2++;
            }
            update_race_panel(0x40, 1);
            return;
        case 0x29:
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                cars[_f.car].state = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].position = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.car].status = *(char *)(_f.data_2);
                _f.data_2++;
            }
            if ((network_player + 0) != race_list_owner) {
                set_window_title(1);
            }
            if (windows[0].page_draw == (int)draw_race_page) {
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                show_pick_car_on_track_page();
            }
            return;
        case 0x2b:
            memcpy((int)fastest_pit_times, _f.data_2, 0x30e);
            break;
        case 0x2c:
            memcpy((int)coverage_flags, _f.data_2 - 2, 0x27);
            break;
        }
        if ((network_player + 0) != race_list_owner && race_list_owner != -1) {
            set_window_title(1);
        }
        cars[*(short *)focus_car].team = *(short *)focus_car / 3;
        cars[*(short *)focus_car].seat = *(short *)focus_car % 3;
        page_choice_1 = _f.data_5 - 0x22;
        show_race_list_page();
        *(short *)focus_car = _f.local_3b4;
        return;
    case 0x33:
    case 0x89:
        if (DAT_0071b630 == 0) {
            run_race_action(_f.buffer_4);
        }
        return;
    case 0x3d:
        memcpy((int)coverage_flags, _f.data_2, 0x27);
        return;
    case 0x3e:
        if ((int)&cars[0] != 0 && DAT_0071b630 == 0) {
            _f.local_3bc = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            _f.data_2 = read_car_setup_bytes(_f.local_3bc * 0x1212 + DAT_00638ba8, _f.data_2);
            _f.data_2 = read_car_setup_bytes((_f.local_3bc * 3 + 1) * 0x606 + DAT_00638ba8, _f.data_2);
            _f.data_2 = read_car_setup_bytes((_f.local_3bc * 3 + 2) * 0x606 + DAT_00638ba8, _f.data_2);
        }
        return;
    case 0x3f:
        for (_f.car = 0; _f.car < 0x1a; _f.car++) {
            cars[*(unsigned char *)(_f.data_2)].position = _f.car;
            _f.data_2++;
        }
        update_race_panel(0x40, 1);
        return;
    case 0x5b:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        for (_f.car = 0; _f.car < _f.team; _f.car++) {
            _f.local_d8 = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            cars[_f.local_d8].position = *(unsigned char *)(_f.data_2);
            _f.data_2++;
        }
        update_race_panel(0x40, 1);
        return;
    case 0x34:
        _f.team = *(unsigned char *)(_f.data_2);
        switch (_f.team) {
        case 0:
            break;
        case 1:
            if (race_view_on == 0 || two_cars_view_on != 0) {
                return;
            }
            break;
        }
        show_message(main_window, _f.data_2 + 2, strchr(_f.data_2 + 2, 0) + 1, *(unsigned char *)(_f.data_2 + 1));
        return;
    case 0x35:
        _f.team = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.local_d8 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.car = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        if ((_f.car < 0 && *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) < _f.car) || _f.car > 0x64) {
            _f.car = 0;
        }
        else {
            if (_f.car > 0 && *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) > 4 - _f.car) {
                _f.car = 4 - *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8);
            }
        }
        *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) = *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) + _f.car;
        if (*(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) < 0 || *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) > 0xa) {
            *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) = 0;
        }
        else {
            if (*(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) > 4) {
                *(char *)(DAT_006adb2b + _f.team * 0xae + _f.local_d8) = 4;
            }
        }
        return;
    case 0x36:
        add_race_message(_f.data_2);
        return;
    case 0x3b:
        for (_f.car = 0; _f.car < 0xe; _f.car++) {
            teams[_f.car].race_driver[0] = *(char *)(_f.data_2);
            _f.data_2++;
            teams[_f.car].race_driver[1] = *(char *)(_f.data_2);
            _f.data_2++;
            teams[_f.car].race_driver[2] = *(char *)(_f.data_2);
            _f.data_2++;
        }
        return;
    case 0x37:
        DAT_00645fd0++;
        if (DAT_00645fd0 >= network_players) {
            send_packet(0x38, 0, 0xfb, 0, (int)player_team, 2);
        }
        return;
    case 0x38:
        close_notice();
        begin_session(0);
        return;
    case 0x39:
        _f.team = race_seat;
        _f.local_d8 = race_team;
        _f.car = *(short *)focus_car;
        race_seat = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        race_team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        *(short *)focus_car = race_team * 3 + race_seat;
        send_watched_car_out();
        *(short *)focus_car = _f.car;
        race_team = _f.local_d8;
        race_seat = _f.team;
        return;
    case 0x42:
        if (_f.local_e8 != 0) {
            coverage_queue_length = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
            for (_f.car = 0; _f.car < coverage_queue_length; _f.car++) {
                tv_events[_f.car].kind = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                tv_events[_f.car].car = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
                tv_events[_f.car].other_car = *(int *)(_f.buffer_4);
                _f.buffer_4 += 4;
            }
            show_tv_report_panel();
        }
        return;
    case 0x3c:
        if (_f.local_e8 != 0) {
            _f.local_3c0 = 0;
            _f.team = 0xc;
            car_out_count = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            for (_f.car = 0; ((&car_out_count)[0] + 0) > _f.car; _f.car++) {
                memcpy((int)(&cars_out[_f.car]), _f.data_2, _f.team);
                _f.data_2 += _f.team;
            }
            if (_f.local_4 == 0 && push_window(0) != -1) {
                _f.local_3c0 = 1;
            }
            share_waiting_cars();
            if (_f.local_3c0 != 0) {
                pop_window();
            }
        }
        return;
    case 0x43:
        if (DAT_0071b630 == 0) {
            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                cars[_f.car].position = 0x27;
                cars[_f.car].status = 8;
            }
            _f.team = *(unsigned char *)(_f.data_2);
            _f.data_2++;
            for (_f.car = 0; _f.car < _f.team; _f.car++) {
                _f.local_d8 = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.local_d8].laps_since_pit = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.local_d8].lap = *(char *)(_f.data_2);
                _f.data_2++;
                cars[_f.local_d8].state = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                cars[_f.local_d8].status = 5;
                cars[_f.local_d8].position = _f.car;
                _f.local_3c4 = (int)(DAT_00662c80 + _f.local_d8 * 0x438 + (cars[_f.local_d8].lap - 1) * 0xc);
                *(short *)(_f.local_3c4 + 2) = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                *(short *)(_f.local_3c4 + 4) = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                *(short *)(_f.local_3c4 + 6) = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                *(short *)(_f.local_3c4 + 8) = *(unsigned char *)(_f.data_2);
                _f.data_2++;
                *(short *)(_f.local_3c4 + 8) = *(unsigned char *)(_f.data_2) << 8 | *(short *)(_f.local_3c4 + 8);
                _f.data_2++;
            }
        }
        if (two_cars_view_on != 0) {
            update_race_panel(2, 1);
        }
        else {
            show_two_cars_page();
        }
        return;
    case 0x51:
        _f.team = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.local_d8 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.car = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        add_news(_f.team, _f.local_d8, _f.car);
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_news_page) {
            page_context = 0;
            show_all_news(page_choice_1);
        }
        return;
    case 0x52:
        for (_f.team = 0; _f.team < 7; _f.team++) {
            *(int *)((char *)&_f.kind + _f.team * 4) = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
        }
        play_commentary(_f.kind, _f.local_3dc | 6, _f.local_3d8, _f.local_3d4, _f.local_3d0, _f.local_3cc, _f.local_3c8);
        return;
    case 0x53:
        receive_event(_f.buffer_4);
        return;
    case 0x54:
        FUN_004cb710(_f.buffer_4, _f.size);
        return;
    case 0x55:
        FUN_004cb730(_f.buffer_4, _f.size);
        FUN_004cb750();
        return;
    case 0x56:
        _f.team = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        current_year = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        season_number = *(char *)(_f.buffer_4);
        _f.buffer_4 += 4;
        teams[_f.team].engine = *(char *)(_f.buffer_4);
        _f.buffer_4 += 4;
        teams[_f.team].cash = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        teams[_f.team].chassis_percent = *(char *)(_f.buffer_4);
        _f.buffer_4 += 4;
        teams[_f.team].chassis_work_needed = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        teams[_f.team].chassis_work = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        teams[_f.team].chassis_year = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        for (_f.car = 0; _f.car < 3; _f.car++) {
            chassis[_f.team][_f.car].engine_fitted = *(char *)(_f.buffer_4);
            _f.buffer_4 += 4;
            chassis[_f.team][_f.car].season_built = *(int *)(_f.buffer_4);
            _f.buffer_4 += 4;
        }
        return;
    case 0x57:
        DAT_005ca00c++;
        if (network_players == DAT_005ca00c) {
            close_notice();
            sprintf((int)_f.other_name, (int)DAT_0071b7cc, (int)game_folder);
            save_or_load(1, (int)_f.other_name);
            send_file(0xfb, (int)_f.other_name, 0x58);
        }
        return;
    case 0x5a:
        DAT_005ca004++;
        if (network_players == DAT_005ca004) {
            close_notice();
            sprintf((int)_f.other_name, (int)DAT_0071b7dc, (int)game_folder);
            save_or_load(1, (int)_f.other_name);
            send_file(0xfb, (int)_f.other_name, 0x59);
        }
        return;
    case 0x71:
        DAT_005ca004++;
        if (network_players == DAT_005ca004) {
            close_notice();
            sprintf((int)_f.other_name, (int)DAT_0071b7ec, (int)game_folder);
            save_or_load(1, (int)_f.other_name);
            send_file(0xfb, (int)_f.other_name, 0x70);
        }
        return;
    case 0x68:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        for (_f.car = 0; _f.car < 0x13; _f.car++) {
            _f.data = _f.data_2;
            _f.data_2++;
            fitted_part(_f.team, _f.local_d8, _f.car, *(unsigned char *)(_f.data), 1);
            chassis[_f.team][_f.local_d8].condition[_f.car] = *(unsigned char *)(_f.data_2);
            _f.data_2++;
        }
        teams[_f.team].cash = *(int *)(_f.data_2);
        if (((&page_choice_1)[0] + 0) == _f.team && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            if (DAT_00695f00 == (int)draw_internals_page) {
                load_internal_part_pictures();
            }
            else {
                if (DAT_00695f00 == (int)draw_externals_page) {
                    load_external_part_pictures();
                }
            }
            show_page(0);
        }
        return;
    case 0x64:
        set_window_title(0);
        DAT_0071b634 = 1;
        if (DAT_00695f00 == (int)draw_live_results_page) {
            page_context = 1;
            active_control = 1;
            live_results_page_action();
        }
        else {
            if (DAT_00695f00 == (int)draw_pick_car_on_track_page) {
                active_control = 1;
                pick_car_on_track_page_action();
            }
            else {
                active_control = 1;
                race_list_page_action();
            }
        }
        DAT_0071b634 = 0;
        return;
    case 0x69:
        load_high_scores();
        insert_high_score(_f.data_2);
        if (DAT_00695f00 == (int)draw_high_scores_page) {
            show_page(0);
        }
        return;
    case 0x6a:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        chassis[_f.team][_f.local_d8].front_wing = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        chassis[_f.team][_f.local_d8].rear_wing = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_car_setup_page && ((&page_choice_1)[0] + 0) == _f.team && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            fill_setup_fields();
            show_page(0);
        }
        return;
    case 0x6b:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        cars[_f.team].state = _f.local_d8;
        return;
    case 0x6c:
        _f.team = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        _f.local_d8 = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        chassis[_f.team][_f.local_d8].tyre_pressure = *(int *)(_f.buffer_4);
        _f.buffer_4 += 4;
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_car_setup_page && ((&page_choice_1)[0] + 0) == _f.team && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            fill_setup_fields();
            show_page(0);
        }
        return;
    case 0x6d:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        chassis[_f.team][_f.local_d8].gears = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        for (_f.car = 0; _f.car < 7; _f.car++) {
            chassis[_f.team][_f.local_d8].gear_ratio[_f.car] = *(unsigned char *)(_f.data_2);
            _f.data_2++;
        }
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_car_setup_page && ((&page_choice_1)[0] + 0) == _f.team && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            fill_setup_fields();
            show_page(0);
        }
        return;
    case 0x6e:
        show_own_career_end(_f.buffer_4);
        return;
    case 0x72:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        teams[_f.team].difficulty = *(char *)(_f.data_2);
        _f.data_2++;
        return;
    case 0x76:
        DAT_0071b630 = 1;
        return;
    case 0x77:
        _f.team = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        _f.local_d8 = *(unsigned char *)(_f.data_2);
        _f.data_2++;
        for (_f.car = 0; _f.car < 6; _f.car++) {
            *(char *)(DAT_0069f978 + _f.car * 3 + _f.team * 0xe78 + _f.local_d8) = *(char *)(_f.data_2);
            _f.data_2++;
        }
        return;
    case 0x78:
        packet_count = 0;
        close_notice();
        return;
    case 0xfa:
        if (network_mode == 2 && network_player != 0) {
            SetTimer(main_window, 0x1e, 0xfa0, 0);
        }
        return;
    case 0xfb:
        KillTimer(main_window, 0x1e);
        return;
    case 0x7f:
        *(char *)(DAT_0066d1b4 + *(int *)(param_1 + 0xa)) = 1;
        DAT_00589fa2++;
        if (DAT_00589fa2 == network_players) {
            enable_control(1, 1);
            store_window(0, main_window);
        }
        return;
    case 0x81:
        leave_network_game();
        show_career_end_page();
        return;
    case 0x88:
        session_started = *(char *)(_f.buffer_4);
        if (session_started != 0 && DAT_00695f00 == (int)draw_start_lights_page) {
            open_race_page();
        }
        return;
    case 0x8b:
        _f.team = *(short *)(_f.buffer_3);
        _f.buffer_3 += 2;
        memcpy((int)(transport_plans[_f.team].wanted), _f.buffer_3, 0xe);
        return;
    case 0xfc:
    case 0xfe:
        receive_tag_packet(_f.buffer_4);
        return;
    case 0xfd:
        if (network_mode == 0x63 || network_mode == 1) {
            load_backdrop((int)_f.name, 0);
        }
        else {
            load_backdrop(_f.data_2, 0);
        }
        save_screen();
        show_page(0);
        return;
    }
}
