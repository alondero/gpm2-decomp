// MATCH: exact
// Oracle function at virtual address 0x004fceb0.

#include "result.h"
#include "window.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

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
extern char DAT_0042a450[];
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
extern char DAT_0054e6c0[];
extern char DAT_0054e6f4;
extern int DAT_0055d418;
extern char DAT_0055dc20[];
extern int DAT_0057b294;
extern int link_window;
extern int network_player;
extern int network_players;
extern int network_mode;
extern char link_players[];
extern char DAT_00589f02[];
extern unsigned char DAT_00589fa2;
extern int race_list_owner;
extern unsigned char DAT_00589fac;
extern int DAT_00589fc0;
extern int DAT_00589fd0;
extern int DAT_00589fd4;
extern unsigned char DAT_00589fd8;
extern int DAT_0058abe0;
extern int DAT_005ca004;
extern int DAT_005ca00c;
extern int DAT_005ca098;
extern char DAT_005ca180[];
extern int DAT_00638ba8;
extern short race_team;
extern char focus_car[];
extern short page_context;
extern unsigned char DAT_00645dd7;
extern unsigned char DAT_00645fd0;
extern char DAT_00646057[];
extern char DAT_00646670[];
extern char car_incident[];
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_006514e0[];
extern char DAT_00662c80[];
extern char DAT_0066d1b4[];
extern short DAT_0066d252;
extern char DAT_0066d270[];
extern int DAT_0066d3a8;
extern short race_view_on;
extern unsigned char session_type;
extern char DAT_0066dea0[];
extern char DAT_0066dea4[];
extern char DAT_0066dea8[];
extern char DAT_0066e4e0[];
extern unsigned short race_flags;
extern int DAT_0066e50c;
extern char DAT_0066e540[];
extern short two_cars_view_on;
extern char session_started;
extern short race_seat;
extern int DAT_00695f00;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069cba4;
extern short DAT_0069cbb0;
extern short DAT_0069cbca;
extern short DAT_0069cbe4;
extern char DAT_0069cf30[];
extern char team_names[];
extern char DAT_0069eb30[];
extern char DAT_0069eb35[];
extern char DAT_0069eb37[];
extern char DAT_0069eb38[];
extern char DAT_0069eb3c[];
extern char DAT_0069eb3e[];
extern char DAT_0069eb3f[];
extern char DAT_0069eb44[];
extern char DAT_0069eb48[];
extern char DAT_0069eb4a[];
extern char DAT_0069eb4b[];
extern char DAT_0069eb50[];
extern char DAT_0069eb51[];
extern char DAT_0069eb52[];
extern char DAT_0069eb66[];
extern char DAT_0069eb68[];
extern char DAT_0069eb6a[];
extern char DAT_0069eb6c[];
extern char DAT_0069f050[];
extern char DAT_0069f16c[];
extern char DAT_0069f4ec[];
extern char DAT_0069f621[];
extern char DAT_0069f622[];
extern char DAT_0069f623[];
extern char DAT_0069f970[];
extern char DAT_0069f971[];
extern char DAT_0069f978[];
extern char DAT_0069f98a[];
extern char season_number;
extern char DAT_006adb20[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb2b[];
extern char DAT_006b2e30[];
extern char stages_to_play;
extern char DAT_006b4780[];
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern char DAT_006b479a[];
extern char DAT_006b479c[];
extern char DAT_006b47aa[];
extern char DAT_006b47ae[];
extern char DAT_006b47fa[];
extern char DAT_006b4808[];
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
extern int DAT_0071b944;
extern int DAT_0071be78;
struct block_18 { char bytes[18]; };
extern int show_panel();
extern int close_panel();
extern int show_main_page();
extern int load_team_logo();
extern int palette_is_black();
extern int FUN_004119f0();
extern int load_backdrop();
extern int save_screen();
extern int show_career_options_page();
extern int FUN_0044c070();
extern int show_link_team_selection_panel();
extern int show_area();
extern int show_message(int, int, int, short);
extern int show_page();
extern int enable_control();
extern int FUN_00450a70();
extern int FUN_00453a20();
extern int FUN_00453b20();
extern int show_pick_internal_part_panel();
extern int fitted_part();
extern int show_part_shelf_panel();
extern int FUN_0046aad0();
extern int start_session();
extern int open_race_page();
extern int update_race_panel();
extern int show_pick_car_on_track_page();
extern int pick_car_on_track_page_action();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int fade_to_black();
extern int FUN_004a3d60();
extern int show_banned_teams_page();
extern int show_transport_page();
extern int show_qualifying_times_page();
extern int draw_session_times_page();
extern int save_or_load();
extern int FUN_004accc0();
extern int play_commentary();
extern int FUN_004c0fd0();
extern int FUN_004c3d30();
extern int start_events();
extern int next_event();
extern int FUN_004cb710();
extern int FUN_004cb730();
extern int FUN_004cb750();
extern int FUN_004cbc60();
extern int show_career_end_page();
extern int find_ended_team();
extern int FUN_004d20a0();
extern int FUN_004d2150();
extern int FUN_004d69e0();
extern int FUN_004e5490();
extern int FUN_004e5540();
extern int add_news();
extern int show_all_news();
extern int close_windows();
extern int hide_windows();
extern int store_window();
extern int push_window();
extern int pop_window();
extern int FUN_00502130();
extern int FUN_005022e0();
extern int FUN_00504ca0();
extern int FUN_00504cf0();
extern int send_file();
extern int send_packet();
extern int notice_is_open();
extern int show_waiting_notice();
extern int show_notice();
extern int open_notice();
extern int close_notice();
extern int wait_for_network();
extern int FUN_005094c0();
extern int FUN_00509ad0();
extern int no_action();
extern int set_cursor();
extern int FUN_00509f70();
extern int FUN_0050a340();
extern int FUN_0050ab10();
extern int FUN_0050ab30();
extern int FUN_0050abc0();
extern int FUN_0050ad70();
extern int FUN_0050add0();
extern int FUN_0050b0c0();
extern int show_start_lights_page();
extern int FUN_0050be40();
extern int FUN_0050bf20();
extern int FUN_00512f50();
extern int FUN_005131c0();
extern int show_tv_report_panel();
extern int show_race_list_page();
extern int race_list_page_action();
extern int live_results_page_action();
extern int FUN_00523150();
extern int FUN_005272f0();
extern int show_two_cars_page();
extern int FUN_0052f410();
extern int FUN_0052ffd0();
extern int FUN_00530580();
extern int FUN_005309c0();
extern int FUN_00530fa0();
extern int FUN_005315d0();
extern int FUN_00531c30();
extern int FUN_00532910();
extern int FUN_00532e50();
extern int FUN_00533b50();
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

void FUN_004fceb0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_428;
        int local_424;
        int local_420;
        int local_41c;
        int local_418;
        int local_414;
        int local_410;
        int local_40c;
        int local_408;
        int local_404;
        int local_400;
        int local_3fc;
        int local_3f8;
        int local_3f4;
        int local_3f0;
        int local_3ec;
        int local_3e8;
        int local_3e4;
        int local_3e0;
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
        int local_3b0;
        int local_3ac;
        int local_3a8;
        int local_3a4;
        int local_3a0;
        int local_39c;
        char local_398[200];
        int local_2d0;
        char local_2cc[200];
        int local_204;
        int local_200;
        int local_1fc;
        int local_1f8;
        int local_1f4;
        char local_1f0[2];
        int local_1ee;
        char pad_1[14];
        unsigned char local_1dc;
        char pad_2[3];
        char local_1d8[2];
        int local_1d6;
        char pad_3[14];
        int local_1c4;
        char local_1c0[200];
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        char local_d4[200];
        int local_c;
        char local_8;
        char pad_4[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_f8 = param_2;
    _f.local_e4 = param_2;
    _f.local_f0 = param_2;
    _f.local_c = *(int *)(param_1 + 2);
    _f.local_dc = *(int *)(param_1 + 6);
    _f.local_e8 = 0;
    _f.local_4 = 0;
    if ((int)DAT_0055dc20 != 0) {
        sprintf((int)_f.local_1c0, "%s\\%s", (int)game_folder, (int)DAT_0055dc20);
    }
    FUN_0050abc0();
    if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_race_page || windows[0].page_draw == (int)draw_race_page)) {
        _f.local_e8 = 1;
        if (DAT_00695f00 == (int)draw_race_page) {
            _f.local_4 = 1;
        }
    }
    switch (_f.local_c) {
    case 0:
        return;
    case 0x63:
        no_action("SM_MSG_LOAD_FILE_PROMPT");
        if (network_player != 0 && notice_is_open() == 0) {
            show_waiting_notice();
        }
        return;
    case 0x17:
        switch (*(unsigned char *)(_f.local_f8)) {
        case 0:
        case 1:
        case 2:
            no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_AS_GIVEN");
        case 3:
            no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_FILE_FROM_MSG");
            *(struct block_18 *)_f.local_1d8 = *(struct block_18 *)(param_1);
            if (DAT_0054e6f4 != 0) {
                *(struct block_18 *)_f.local_1f0 = *(struct block_18 *)(param_1);
                _f.local_1ee = *(unsigned char *)(_f.local_f8 + 1);
                sprintf((int)_f.local_d4, "%s%s", (int)(DAT_0054e6c0 + 0x34), _f.local_f8 + 2);
                _f.local_1dc = 0x80;
                FUN_004fceb0((int)_f.local_1f0, (int)_f.local_d4);
                if (DAT_00695f00 != (int)draw_transport_page) {
                    close_notice();
                }
                return;
            }
            else {
                _f.local_1dc = *(char *)(_f.local_f8 + 2);
                sprintf((int)_f.local_d4, "%s\\TempFile.Net", (int)game_folder, _f.local_f8 + 2);
                if ((_f.local_1dc & 0x7f) == 0) {
                    _f.local_1c4 = _lcreat((int)_f.local_d4, 0);
                }
                else {
                    _f.local_1c4 = _lopen((int)_f.local_d4, 1);
                    _llseek(_f.local_1c4, 0, 2);
                }
                _hwrite(_f.local_1c4, _f.local_f8 + 3, *(int *)(param_1 + 6) - 3);
                _lclose(_f.local_1c4);
                Sleep(0x14);
            }
            if ((char)(_f.local_1dc & 0x7f) == 3) {
                _f.local_e0 = 2;
            }
            _f.local_e0 = 3;
            if ((_f.local_1dc & 0x80) != 0) {
                no_action("LAST PART OF FILE");
                FUN_00509f70();
                switch (*(unsigned char *)(_f.local_f8)) {
                case 0:
                    no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_START:get file");
                    save_or_load(0x400, (int)_f.local_d4);
                    *(short *)player_team = network_player;
                    strcpy((int)(link_players + *(short *)player_team * 0x22 + 4), (int)(team_names + teams[*(short *)player_team].name * 0x14));
                    load_team_logo();
                    FUN_004accc0();
                    if (network_mode == 2) {
                        send_packet(0x82, 0, 0xfc, 0, (int)player_team, 2);
                    }
                    break;
                default:
                    _f.local_1d6 = *(unsigned char *)(_f.local_f8 + 1);
                    FUN_004fceb0((int)_f.local_1d8, (int)_f.local_d4);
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
        save_or_load(0x400, _f.local_f8);
        *(short *)player_team = network_player;
        strcpy((int)(link_players + *(short *)player_team * 0x22 + 4), (int)(team_names + teams[*(short *)player_team].name * 0x14));
        DAT_00589fd4 = 0;
        load_team_logo();
        FUN_004accc0();
        FUN_00450a70();
        FUN_0044c070();
        send_packet(0x82, 0, 0xfc, 0, (int)player_team, 2);
        return;
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x82:
        switch (_f.local_c) {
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
        DAT_00589fd8++;
        if (DAT_00589fd8 == network_players) {
            FUN_0050ad70();
            close_notice();
            switch (_f.local_c) {
            case 0x79:
                FUN_0050a340(0xfe, 2, 0, 0);
                break;
            case 0x7a:
            case 0x82:
                FUN_00533b50();
                break;
            case 0x7b:
                send_packet(0x7e, 0, 0xfe, 0, (int)player_team, 2);
                close_notice();
                *(short *)player_team = network_player;
                load_team_logo();
                next_event();
                break;
            case 0x7c:
                send_packet(0x7d, 0, 0xfb, 0, _f.local_f8, 1);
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
        send_packet(0x84, 0, 0xfd, 0, _f.local_f8, 2);
        return;
    case 0x84:
        if (network_player != 0) {
            if (*(unsigned char *)(_f.local_f8) == network_player && *(unsigned char *)(_f.local_f8 + 1) == 1) {
                send_packet(0x86, 0, 0xfc, 0, _f.local_f8, 2);
            }
            else {
                send_packet(0x85, 0, 0xfc, 0, _f.local_f8, 2);
            }
            if (*(unsigned char *)(_f.local_f8) != network_player) {
                if (*(unsigned char *)(_f.local_f8) != 0) {
                    LoadStringA(app_instance, 0x3b50, (int)text_buffer, 0xff);
                    _f.local_3e4 = (int)text_buffer;
                    show_message(main_window, _f.local_3e4, "Grand Prix Manager 2", 0);
                }
                else {
                    LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
                    _f.local_3e8 = (int)text_buffer;
                    show_message(main_window, _f.local_3e8, "Grand Prix Manager 2", 0);
                }
            }
        }
        return;
    case 0x85:
    case 0x86:
        DAT_00589fac++;
        if (DAT_00589fac == network_players) {
            FUN_00504cf0();
            if (*(unsigned char *)(_f.local_f8) != network_player) {
                if (*(unsigned char *)(_f.local_f8) != 0) {
                    LoadStringA(app_instance, 0x3b50, (int)text_buffer, 0xff);
                    _f.local_3ec = (int)text_buffer;
                    show_message(main_window, _f.local_3ec, "Grand Prix Manager 2", 0);
                }
                else {
                    LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
                    _f.local_3f0 = (int)text_buffer;
                    show_message(main_window, _f.local_3f0, "Grand Prix Manager 2", 0);
                }
            }
            if (*(unsigned char *)(_f.local_f8) == network_player && *(unsigned char *)(_f.local_f8 + 1) != 0) {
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
        FUN_00502130(*(unsigned char *)(_f.local_f8));
        return;
    case 0x5e:
        if (panel_draw == (int)draw_link_team_selection_panel) {
            _f.local_1f4 = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            if (((&network_player)[0] + 0) != _f.local_1f4) {
                DAT_0069cba4 = *(char *)(_f.local_e4);
                show_panel(0);
            }
        }
        return;
    case 0x5f:
        if (*(int *)(_f.local_e4) == 0x64) {
            close_notice();
            DAT_0055d418 = 0;
            show_link_team_selection_panel();
        }
        else {
            if (*(int *)(_f.local_e4) == 0xc8) {
            }
            else {
                if (((&network_player)[0] + 0) == *(int *)(_f.local_e4)) {
                    _f.local_1f8 = 0xc8;
                    send_packet(0x5f, 0, 0xfe, 0, (int)&_f.local_1f8, 4);
                }
                else {
                    _f.local_1fc = 0x64;
                    send_packet(0x5f, 0, 0xfe, 0, (int)&_f.local_1fc, 4);
                    close_notice();
                    DAT_0055d418 = 0;
                    show_link_team_selection_panel();
                }
            }
        }
        return;
    case 0x61:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        for (_f.local_f4 = 0; _f.local_f4 < _f.local_e0; _f.local_f4++) {
            _f.local_d8 = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[_f.local_d8].qualifying_minutes = 0x270f;
            cars[_f.local_d8].best_lap_is_new = 0;
            cars[_f.local_d8].grid_slot = _f.local_f4;
            cars[_f.local_d8].status = 2;
        }
        if (DAT_00695f00 == (int)draw_qualifying_times_page) {
            draw_session_times_page();
            show_area(0, 0, 0x280, 0x1cc);
        }
        return;
    case 0x60:
        _f.local_2d0 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_200 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_204 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        close_notice();
        switch (_f.local_2d0) {
        case 1:
            LoadStringA(app_instance, 0x3b5d, (int)text_buffer, 0xff);
            _f.local_3f4 = (int)text_buffer;
            strcpy((int)_f.local_2cc, _f.local_3f4);
            break;
        case 2:
            LoadStringA(app_instance, 0x3b5e, (int)text_buffer, 0xff);
            _f.local_3f8 = (int)text_buffer;
            strcpy((int)_f.local_2cc, _f.local_3f8);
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
        show_message(main_window, (int)_f.local_2cc, "Grand Prix Manager 2", 0);
        return;
    case 0x7e:
        set_cursor(0x7f00);
        close_notice();
        FUN_004c3d30();
        return;
    case 0x16:
        network_player = *(unsigned char *)(param_1 + 0xe);
        network_players = (unsigned int)*(unsigned short *)(param_1 + 0xe) >> 8 & 0xff;
        network_mode = 2;
        *(char *)(link_players + network_player * 0x22) = 0;
        *(short *)(DAT_00589f02 + network_player * 0x22) = *(unsigned char *)(param_1 + 0xe);
        return;
    case 0x67:
        _f.local_39c = _f.local_f8;
        LoadStringA(app_instance, 0x3b93, (int)text_buffer, 0xff);
        _f.local_3fc = (int)text_buffer;
        FUN_00509ad0(_f.local_3fc);
        for (_f.local_f4 = 0; ((&network_players)[0] + 0) > _f.local_f4; _f.local_f4++) {
            FUN_00509ad0(_f.local_39c);
            _f.local_39c = strchr(_f.local_39c, 0) + 1;
        }
        memset((int)_f.local_398, 0x2d, 0xc6);
        FUN_00509ad0((int)_f.local_398);
        return;
    case 0xc:
        if (*(unsigned char *)(param_1) != 0) {
            switch (*(int *)(param_1 + 0xe)) {
            case 0x86:
                FUN_004119f0();
                FUN_00504cf0();
                DestroyWindow(link_window);
                break;
            case 0x85:
                FUN_004119f0();
                FUN_00504cf0();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0x15:
                FUN_00504cf0();
                DestroyWindow(link_window);
                break;
            case 0x14:
                FUN_00504cf0();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0x13:
                FUN_004119f0();
                FUN_0050ab10();
                wait_for_network(0xbb8);
                DAT_0071b944 = 0;
                FUN_00504cf0();
                wait_for_network(0x7d0);
                DestroyWindow(main_window);
                break;
            case 0xf:
                FUN_00504cf0();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0xe:
                FUN_00504cf0();
                DestroyWindow(link_window);
                break;
            case 0x12:
                FUN_00504cf0();
                break;
            case 0x5f:
                break;
            case 0x6e:
            case 0x73:
            case 0x81:
                FUN_00504cf0();
                break;
            case 0x70:
                if (network_player == 0) {
                    close_notice();
                    if (find_ended_team() != -1) {
                        FUN_004d20a0();
                    }
                    else {
                        FUN_004a3d60();
                    }
                }
                break;
            }
        }
        return;
    case 0x46:
        close_notice();
        save_or_load(0x400, (int)_f.local_1c0);
        *(short *)player_team = network_player;
        load_team_logo();
        show_main_page();
        return;
    case 0x48:
        memcpy((int)(&teams[*(unsigned char *)(_f.local_f8)].contracts[*(unsigned char *)(_f.local_f8 + 1)]), _f.local_f8 + 2, 4);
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
        memcpy((int)(&teams[*(unsigned char *)(_f.local_f8)].contracts[*(unsigned char *)(_f.local_f8 + 1)]), _f.local_f8 + 2, 0x34);
    case 0x4b:
        if (_f.local_c == 0x4b) {
            memcpy((int)(&drivers[*(unsigned char *)(_f.local_f8)]), _f.local_f8 + 2, 0x34);
        }
        if (ui_mode == 0xb) {
            if (DAT_00695f00 == (int)draw_personnel_summary_page || DAT_00695f00 == (int)draw_team_drivers_page) {
                show_page(0);
            }
        }
        else {
            if (ui_mode == 0xa && (panel_draw == (int)draw_pick_driver_to_hire_panel || panel_draw == (int)DAT_0042a450 || panel_draw == (int)draw_pick_driver_to_view_panel)) {
                show_panel(0);
            }
        }
        return;
    case 0x4e:
        memcpy((int)(DAT_006b2e30 + *(unsigned char *)(_f.local_f8) * 0x1a), _f.local_f8 + 2, 0x1a);
        return;
    case 0x4c:
    case 0x8a:
        if (_f.local_e8 != 0 && DAT_0071b630 == 0) {
            _f.local_3a0 = 0;
            if (_f.local_4 == 0 && push_window(0) != -1) {
                _f.local_3a0 = 1;
            }
            FUN_00530580(_f.local_f8);
            if (_f.local_3a0 != 0) {
                pop_window();
            }
        }
        return;
    case 0xf:
    case 0x73:
        LoadStringA(app_instance, 0x3b1d, (int)text_buffer, 0xff);
        _f.local_400 = (int)text_buffer;
        show_message(main_window, _f.local_400, "Grand Prix Manager 2", 0);
        FUN_00504ca0();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case 0x14:
    case 0x15:
        LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
        _f.local_404 = (int)text_buffer;
        show_message(main_window, _f.local_404, "Grand Prix Manager 2", 0);
        FUN_00504cf0();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case 0x12:
    case 0x13:
        _f.local_e0 = *(int *)(param_1 + 0xa);
        { goto LAB_004fe386; }
        goto LAB_004fe386;
    LAB_004fe386:
        ;
        if (network_player == 0) {
            LoadStringA(app_instance, 0x3b50, (int)text_buffer, 0xff);
            _f.local_408 = (int)text_buffer;
            show_message(main_window, _f.local_408, "Grand Prix Manager 2", 0);
        }
        else {
            LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
            _f.local_40c = (int)text_buffer;
            show_message(main_window, _f.local_40c, "Grand Prix Manager 2", 0);
        }
        FUN_00504cf0();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case 0x10:
        if (network_mode == 0x63 || network_mode == 1) {
            FUN_005022e0((int)_f.local_1c0);
        }
        else {
            FUN_005022e0(_f.local_f8);
        }
        DAT_00589fd0++;
        if (network_players <= DAT_00589fd0) {
            wait_for_network(0x5dc);
            FUN_00533b50();
            close_notice();
            if (save_or_load(DAT_00589fc0, (int)DAT_0071b7bc) == 0) {
                FUN_0050a340(0xfd, 1, 0, 0);
            }
            wait_for_network(0x1f4);
        }
        return;
    case 0x40:
        if (network_player != 0) {
            if (network_mode == 0x63 || network_mode == 1) {
                _f.local_3a8 = _lopen((int)_f.local_1c0, 0);
                _lread(_f.local_3a8, (int)&_f.local_3a4, 4);
                _lread(_f.local_3a8, (int)DAT_005ca180, 0xdc0);
                _lclose(_f.local_3a8);
            }
            else {
                _f.local_3ac = param_2;
                _f.local_3a4 = *(int *)(_f.local_3ac);
                _f.local_3ac += 4;
                memcpy((int)DAT_005ca180, _f.local_3ac, 0xdc0);
            }
            DAT_005ca098 = _f.local_3a4;
        }
        else {
            start_events();
        }
        close_notice();
        return;
    case 0x41:
        if (network_player != 0) {
            if (network_mode == 0x63 || network_mode == 1) {
                strcpy((int)_f.local_d4, (int)_f.local_1c0);
            }
            else {
                strcpy((int)_f.local_d4, _f.local_f8);
            }
            save_or_load(0x400, (int)_f.local_d4);
            *(short *)player_team = network_player;
            load_team_logo();
            DAT_00589fd8 = 0;
            FUN_0050ab30();
            if (network_mode == 2) {
                send_packet(0x7b, 0, 0xfc, 0, (int)player_team, 2);
            }
            else {
                set_cursor(0x7f00);
                close_notice();
                wait_for_network(0x1f4);
                FUN_004c3d30();
            }
        }
        else {
            if (network_mode == 2) {
                DAT_00589fd8 = 1;
            }
            else {
                *(short *)player_team = network_player;
                load_team_logo();
                next_event();
            }
        }
        return;
    case 0x65:
        _f.local_f8++;
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_f4 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        teams[_f.local_e0].line_progress[_f.local_f4] = *(char *)(_f.local_f8);
        _f.local_f8++;
        return;
    case 0x66:
        _f.local_ec = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        for (_f.local_f4 = 0; _f.local_f4 < 0x10; _f.local_f4++) {
            *(char *)(DAT_0069f16c + (_f.local_d8 << 4) + ((&_f.local_e0)[0] + 0) * 0xe78 + _f.local_f4) = *(char *)(_f.local_f8);
            _f.local_f8++;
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
        if (_f.local_ec == 0 && *(short *)player_team == _f.local_e0) {
            LoadStringA(app_instance, 0x3b85, (int)text_buffer, 0xff);
            _f.local_410 = (int)text_buffer;
            show_message(main_window, _f.local_410, "Grand Prix Manager 2", 0);
        }
        return;
    case 0x11:
    case 0x20:
    case 0x58:
    case 0x59:
    case 0x6f:
    case 0x70:
        if (network_mode == 0x63 || network_mode == 1) {
            strcpy((int)_f.local_d4, (int)_f.local_1c0);
        }
        else {
            strcpy((int)_f.local_d4, _f.local_f8);
        }
        save_or_load(0x400, (int)_f.local_d4);
        if (network_mode == 2) {
            DAT_00589fd8 = 0;
            LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
            _f.local_414 = (int)text_buffer;
            open_notice(_f.local_414, 1, 0);
            send_packet(0x7c, 0, 0xfc, 0, (int)&_f.local_c, 4);
        }
        else {
            FUN_00502130(_f.local_c);
        }
        return;
    case 0x21:
        if (network_mode == 0x63 || network_mode == 1) {
            FUN_005022e0((int)_f.local_1c0);
        }
        else {
            FUN_005022e0(_f.local_f8);
        }
        return;
    case 0x4f:
        if (*(int *)(param_1 + 0xa) != 0) {
            if (network_mode == 0x63 || network_mode == 1) {
                FUN_005022e0((int)_f.local_1c0);
            }
            else {
                FUN_005022e0(_f.local_f8);
            }
        }
        DAT_00645dd7++;
        if (DAT_00645dd7 >= network_players) {
            for (_f.local_f4 = 0; ((&network_players)[0] + 0) > _f.local_f4; _f.local_f4++) {
                FUN_0050be40(_f.local_f4);
                *(char *)(DAT_00646057 + _f.local_f4) = *(char *)focus_car;
            }
            send_packet(0x18, 0, 0xfb, 0, (int)player_team, 2);
        }
        return;
    case 0x1b:
        stages_to_play = *(char *)(param_2);
        return;
    case 0x18:
        FUN_005094c0(0x5a, 0xa);
        close_notice();
        start_session(4);
        return;
    case 0x1d:
        if (DAT_0071b630 != 0) {
            return;
        }
        if (*(int *)(_f.local_e4) != 7) {
            close_notice();
        }
        if (DAT_0071be78 != 0 && *(int *)(_f.local_e4) != 6) {
            return;
        }
        DAT_0071be78 = 0;
        if (network_player == 0) {
            stop_race_clock();
        }
        switch (*(int *)(_f.local_e4)) {
        case 0:
            if (_f.local_e8 == 0 && two_cars_view_on == 0 && (int)&cars[0] != 0) {
                _f.local_e0 = network_player * 3;
                _f.local_e4 += 4;
                cars[_f.local_e0].position = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                cars[_f.local_e0 + 1].position = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                cars[_f.local_e0 + 2].position = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                session_type = *(char *)(_f.local_e4);
                open_race_page();
            }
            break;
        case 1:
            close_windows();
            FUN_0050b0c0();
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
            _f.local_e4 += 4;
            _f.local_e0 = *(int *)(_f.local_e4);
            if (session_type <= _f.local_e0) {
                session_type = (char)_f.local_e0;
                show_start_lights_page();
            }
            break;
        case 2:
            _f.local_e4 += 4;
            session_started = *(char *)(_f.local_e4);
            _f.local_e4 += 4;
            _f.local_e0 = *(int *)(_f.local_e4);
            if (session_type <= _f.local_e0) {
                DAT_0071be78 = 1;
                session_type = (char)_f.local_e0;
                _f.local_e4 += 4;
                DAT_0054e124 = *(char *)(_f.local_e4);
                _f.local_e4 += 4;
                DAT_0054e125 = *(char *)(_f.local_e4);
                _f.local_e4 += 4;
                DAT_0054e126 = *(char *)(_f.local_e4);
                _f.local_e4 += 4;
                _f.local_e0 = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                _f.local_d8 = *(int *)(_f.local_e4);
                if ((race_flags & 0x10) != 0) {
                    _f.local_e4 += 4;
                    race_flags = *(int *)(_f.local_e4) | 0x10;
                }
                else {
                    _f.local_e4 += 4;
                    race_flags = *(int *)(_f.local_e4);
                    race_flags = race_flags & 0xffef;
                }
                _f.local_e4 += 4;
                DAT_0071875c = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                *(short *)(network_player * 0x1212 + DAT_00638ba8 + 6) = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                *(short *)((network_player * 3 + 1) * 0x606 + DAT_00638ba8 + 6) = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                *(short *)((network_player * 3 + 2) * 0x606 + DAT_00638ba8 + 6) = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                *(char *)(network_player * 0x1212 + DAT_00638ba8 + 0x21) = *(char *)(_f.local_e4);
                _f.local_e4 += 4;
                *(char *)((network_player * 3 + 1) * 0x606 + DAT_00638ba8 + 0x21) = *(char *)(_f.local_e4);
                _f.local_e4 += 4;
                *(char *)((network_player * 3 + 2) * 0x606 + DAT_00638ba8 + 0x21) = *(char *)(_f.local_e4);
                hide_windows();
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                FUN_005131c0(network_player, _f.local_e0, _f.local_d8);
            }
            break;
        case 3:
            if (DAT_00695f00 == (int)draw_scrutineering_page) {
                break;
            }
            close_windows();
            _f.local_e4 += 4;
            race_finishers[0].car = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            race_finishers[1].car = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            race_finishers[2].car = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            fade_to_black((int)no_key_action);
            FUN_0050bf20();
            break;
        case 0xa:
            _f.local_e4 += 4;
            if (((&network_player)[0] + 0) != *(int *)(_f.local_e4)) {
                LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
                _f.local_418 = (int)text_buffer;
                show_notice(_f.local_418, 1, 0);
            }
            if (network_player == 0 && _f.local_e8 != 0) {
                stop_race_clock();
            }
            break;
        case 5:
            _f.local_e4 += 4;
            if (((&network_player)[0] + 0) != *(int *)(_f.local_e4)) {
                LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
                _f.local_41c = (int)text_buffer;
                show_notice(_f.local_41c, 1, 0);
            }
            else {
                if (network_player != 0) {
                    LoadStringA(app_instance, 0x3b25, (int)text_buffer, 0xff);
                    _f.local_420 = (int)text_buffer;
                    show_notice(_f.local_420, 1, 0);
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
            _f.local_e4 += 4;
            _f.local_e0 = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            _f.local_d8 = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            FUN_00531c30(*(int *)(param_1 + 0xa), _f.local_e0, _f.local_d8);
            break;
        case 9:
            if (network_player == 0) {
                stop_race_clock();
            }
            LoadStringA(app_instance, 0x3b24, (int)text_buffer, 0xff);
            _f.local_424 = (int)text_buffer;
            show_notice(_f.local_424, 1, 0);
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
        _f.local_3b0 = (int)&cars[*(unsigned char *)(_f.local_f8)];
        _f.local_f8++;
        FUN_005315d0(_f.local_3b0, _f.local_f8);
        return;
    case 0x50:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_f4 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        switch (_f.local_d8) {
        case 1:
            teams[_f.local_e0].tyre_supplier = (char)_f.local_f4;
            teams[_f.local_e0].tyre_races_left = *(char *)(_f.local_f8);
            teams[_f.local_e0].tyre_races = teams[_f.local_e0].tyre_races_left;
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_tyre_contract_page) {
                show_page(0);
            }
            break;
        case 2:
            teams[_f.local_e0].fuel_supplier = (char)_f.local_f4;
            teams[_f.local_e0].fuel_races_left = *(char *)(_f.local_f8);
            teams[_f.local_e0].fuel_races = teams[_f.local_e0].fuel_races_left;
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_fuel_contract_page) {
                show_page(0);
            }
            break;
        case 3:
            teams[_f.local_e0].parts_supplier = (char)_f.local_f4;
            teams[_f.local_e0].parts_races_left = *(char *)(_f.local_f8);
            teams[_f.local_e0].parts_races = teams[_f.local_e0].parts_races_left;
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_spares_contract_page) {
                show_page(0);
            }
            break;
        case 4:
            teams[_f.local_e0].security_adviser = (char)_f.local_f4;
            if (_f.local_f4 != 5 && *(unsigned char *)(_f.local_f8) != 0) {
                teams[_f.local_e0].security_races_left = *(char *)(_f.local_f8);
                teams[_f.local_e0].security_races = teams[_f.local_e0].security_races_left;
            }
            if (ui_mode == 0xb && DAT_00695f00 == (int)draw_security_contract_page) {
                show_page(0);
            }
            break;
        case 5:
            FUN_004c0fd0(_f.local_e0, _f.local_f4);
            break;
        case 9:
            teams[_f.local_e0].engine_races_left = (char)_f.local_f4;
            if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_personnel_summary_page || DAT_00695f00 == (int)draw_engine_contract_page)) {
                show_page(0);
            }
            break;
        case 8:
            teams[_f.local_e0].engine_seasons = 1;
            teams[_f.local_e0].engine = (char)_f.local_f4;
            if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_personnel_summary_page || DAT_00695f00 == (int)draw_engine_contract_page)) {
                show_page(0);
            }
            break;
        case 6:
            for (_f.local_f4 = 0; _f.local_f4 < 0x4e; _f.local_f4++) {
                _f.local_e0 = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                drivers[_f.local_f4].seat = _f.local_e0 & 3;
                drivers[_f.local_f4].team = _f.local_e0 >> 2;
            }
            if (ui_mode == 0xb && (DAT_00695f00 == (int)draw_team_drivers_page || DAT_00695f00 == (int)draw_personnel_summary_page)) {
                show_page(0);
            }
            else {
                if (ui_mode == 0xa) {
                    if (panel_draw != (int)draw_pick_driver_to_view_panel && panel_draw != (int)DAT_0042a450) {
                    }
                    show_panel(0);
                }
            }
            break;
        }
        if (ui_mode == 0xa && panel_draw == (int)draw_supplier_offer_panel && _f.local_e0 != 5) {
            show_panel(0);
        }
        return;
    case 0x74:
        _f.local_f4 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_e0 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_d8 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        if (_f.local_f4 == 1) {
            FUN_0052ffd0(_f.local_e0, _f.local_d8);
        }
        cars[_f.local_e0].lap = *(char *)(_f.local_e4);
        _f.local_e4 += 4;
        cars[_f.local_e0].stop_counter = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        cars[_f.local_e0].stop_time = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        return;
    case 0x1a:
        if (palette_is_black() != 0) {
            _f.local_e0 = 1;
            fade_to_black((int)no_key_action);
        }
        else {
            _f.local_e0 = 0;
        }
        if (DAT_00695f00 != (int)draw_qualifying_times_page) {
            DAT_00695f00 = (int)draw_qualifying_times_page;
            control_count = 0;
        }
        FUN_005309c0(param_2);
        FUN_00523150();
        if (_f.local_e0 != 0) {
            load_backdrop((int)DAT_0071b7c0, 0x104);
        }
        return;
    case 0x1c:
        FUN_00530fa0(param_2);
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
        FUN_00532910();
        close_notice();
        race_list_owner = *(char *)(_f.local_f8);
        _f.local_f8++;
        if (_f.local_c == 0x2d) {
            _f.local_f8++;
        }
        else {
            *(short *)focus_car = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
        }
        switch (_f.local_c) {
        case 0x22:
            DAT_0066d252 = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            _f.local_f8++;
            for (_f.local_f4 = 0; _f.local_f4 < 0x27; _f.local_f4++) {
                cars[_f.local_f4].status = *(char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].laps = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].minutes = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].seconds = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].fraction = *(unsigned char *)(_f.local_f8) << 8;
                _f.local_f8++;
                race_times[_f.local_f4].fraction = race_times[_f.local_f4].fraction + *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
            }
            break;
        case 0x23:
            DAT_0066d252 = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            _f.local_f8++;
            for (_f.local_f4 = 0; _f.local_f4 < 0x27; _f.local_f4++) {
                cars[_f.local_f4].status = *(char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].state = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].lap = *(char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].laps = cars[_f.local_f4].lap;
                *(char *)(car_incident + _f.local_f4) = *(char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].minutes = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].seconds = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].fraction = *(unsigned char *)(_f.local_f8) << 8;
                _f.local_f8++;
                race_times[_f.local_f4].fraction = race_times[_f.local_f4].fraction + *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                race_times[_f.local_f4].team = cars[_f.local_f4].team;
                race_times[_f.local_f4].driver = cars[_f.local_f4].driver;
            }
            break;
        case 0x24:
            _f.local_8 = *(char *)(_f.local_f8);
            break;
        case 0x25:
            for (_f.local_f4 = 0; _f.local_f4 < 0x27; _f.local_f4++) {
                cars[_f.local_f4].status = *(char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].best_lap_number = *(char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].lap = *(char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].best_minutes = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].best_seconds = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].best_fraction = *(unsigned char *)(_f.local_f8) << 8;
                _f.local_f8++;
                cars[_f.local_f4].best_fraction = cars[_f.local_f4].best_fraction + *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                if (cars[_f.local_f4].best_fraction == 0x270f) {
                    cars[_f.local_f4].best_seconds = 0x270f;
                    cars[_f.local_f4].best_minutes = cars[_f.local_f4].best_seconds;
                }
            }
            break;
        case 0x26:
        case 0x2d:
            cars[*(short *)focus_car].lap = *(char *)(_f.local_f8);
            _f.local_f8++;
            memcpy((int)(DAT_0066e540 + *(short *)focus_car * 0x438), _f.local_f8, _f.local_dc - 3);
            if (_f.local_c == 0x2d) {
                _f.local_3b8 = page_choice_1;
                page_choice_1 = *(short *)focus_car;
                show_page(0);
                set_cursor(0x7f00);
                page_choice_1 = _f.local_3b8;
                return;
            }
            break;
        case 0x27:
            cars[*(short *)focus_car].lap = *(char *)(_f.local_f8);
            _f.local_f8++;
            memcpy((int)(DAT_00646670 + *(short *)focus_car * 0x5a), _f.local_f8, _f.local_dc - 3);
            break;
        case 0x28:
            *(short *)focus_car = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].status = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].fuel_laps = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].lap_target = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].lap = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].race_hours = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].race_minutes = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].race_fraction = *(unsigned char *)(_f.local_f8) << 8;
            _f.local_f8++;
            cars[*(short *)focus_car].race_fraction = cars[*(short *)focus_car].race_fraction + *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].pit_lap[0] = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].pit_lap[1] = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].pit_lap[2] = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].pit_lap[3] = *(char *)(_f.local_f8);
            _f.local_f8++;
            *(char *)(car_incident + *(short *)focus_car) = *(char *)(_f.local_f8);
            _f.local_f8++;
            cars[*(short *)focus_car].team = *(short *)focus_car / 3;
            cars[*(short *)focus_car].seat = *(short *)focus_car % 3;
            memcpy((int)(chassis[cars[*(short *)focus_car].team][cars[*(short *)focus_car].seat].condition), _f.local_f8, 0x28);
            break;
        case 0x2a:
            for (_f.local_f4 = 0; _f.local_f4 < 0x27; _f.local_f4++) {
                cars[_f.local_f4].state = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].position = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
            }
            update_race_panel(0x40, 1);
            return;
        case 0x29:
            for (_f.local_f4 = 0; _f.local_f4 < 0x27; _f.local_f4++) {
                cars[_f.local_f4].state = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].position = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_f4].status = *(char *)(_f.local_f8);
                _f.local_f8++;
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
            memcpy((int)DAT_0069cf30, _f.local_f8, 0x30e);
            break;
        case 0x2c:
            memcpy((int)DAT_0066e4e0, _f.local_f8 - 2, 0x27);
            break;
        }
        if ((network_player + 0) != race_list_owner && race_list_owner != -1) {
            set_window_title(1);
        }
        cars[*(short *)focus_car].team = *(short *)focus_car / 3;
        cars[*(short *)focus_car].seat = *(short *)focus_car % 3;
        page_choice_1 = _f.local_c - 0x22;
        show_race_list_page();
        *(short *)focus_car = _f.local_3b4;
        return;
    case 0x33:
    case 0x89:
        if (DAT_0071b630 == 0) {
            FUN_00532e50(_f.local_e4);
        }
        return;
    case 0x3d:
        memcpy((int)DAT_0066e4e0, _f.local_f8, 0x27);
        return;
    case 0x3e:
        if ((int)&cars[0] != 0 && DAT_0071b630 == 0) {
            _f.local_3bc = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            _f.local_f8 = FUN_005315d0(_f.local_3bc * 0x1212 + DAT_00638ba8, _f.local_f8);
            _f.local_f8 = FUN_005315d0((_f.local_3bc * 3 + 1) * 0x606 + DAT_00638ba8, _f.local_f8);
            _f.local_f8 = FUN_005315d0((_f.local_3bc * 3 + 2) * 0x606 + DAT_00638ba8, _f.local_f8);
        }
        return;
    case 0x3f:
        for (_f.local_f4 = 0; _f.local_f4 < 0x1a; _f.local_f4++) {
            cars[*(unsigned char *)(_f.local_f8)].position = _f.local_f4;
            _f.local_f8++;
        }
        update_race_panel(0x40, 1);
        return;
    case 0x5b:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        for (_f.local_f4 = 0; _f.local_f4 < _f.local_e0; _f.local_f4++) {
            _f.local_d8 = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            cars[_f.local_d8].position = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
        }
        update_race_panel(0x40, 1);
        return;
    case 0x34:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        switch (_f.local_e0) {
        case 0:
            break;
        case 1:
            if (race_view_on == 0 || two_cars_view_on != 0) {
                return;
            }
            break;
        }
        show_message(main_window, _f.local_f8 + 2, strchr(_f.local_f8 + 2, 0) + 1, *(unsigned char *)(_f.local_f8 + 1));
        return;
    case 0x35:
        _f.local_e0 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_d8 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_f4 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        if ((_f.local_f4 < 0 && *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) < _f.local_f4) || _f.local_f4 > 0x64) {
            _f.local_f4 = 0;
        }
        else {
            if (_f.local_f4 > 0 && *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) > 4 - _f.local_f4) {
                _f.local_f4 = 4 - *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8);
            }
        }
        *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) = *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) + _f.local_f4;
        if (*(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) < 0 || *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) > 0xa) {
            *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) = 0;
        }
        else {
            if (*(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) > 4) {
                *(char *)(DAT_006adb2b + _f.local_e0 * 0xae + _f.local_d8) = 4;
            }
        }
        return;
    case 0x36:
        FUN_00512f50(_f.local_f8);
        return;
    case 0x3b:
        for (_f.local_f4 = 0; _f.local_f4 < 0xe; _f.local_f4++) {
            teams[_f.local_f4].race_driver[0] = *(char *)(_f.local_f8);
            _f.local_f8++;
            teams[_f.local_f4].race_driver[1] = *(char *)(_f.local_f8);
            _f.local_f8++;
            teams[_f.local_f4].race_driver[2] = *(char *)(_f.local_f8);
            _f.local_f8++;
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
        FUN_0050add0(0);
        return;
    case 0x39:
        _f.local_e0 = race_seat;
        _f.local_d8 = race_team;
        _f.local_f4 = *(short *)focus_car;
        race_seat = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        race_team = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        *(short *)focus_car = race_team * 3 + race_seat;
        FUN_0052f410();
        *(short *)focus_car = _f.local_f4;
        race_team = _f.local_d8;
        race_seat = _f.local_e0;
        return;
    case 0x42:
        if (_f.local_e8 != 0) {
            DAT_0066e50c = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
            for (_f.local_f4 = 0; _f.local_f4 < DAT_0066e50c; _f.local_f4++) {
                *(int *)(DAT_0066dea0 + (_f.local_f4 << 4)) = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                *(int *)(DAT_0066dea4 + (_f.local_f4 << 4)) = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
                *(int *)(DAT_0066dea8 + (_f.local_f4 << 4)) = *(int *)(_f.local_e4);
                _f.local_e4 += 4;
            }
            show_tv_report_panel();
        }
        return;
    case 0x3c:
        if (_f.local_e8 != 0) {
            _f.local_3c0 = 0;
            _f.local_e0 = 0xc;
            DAT_0066d3a8 = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            for (_f.local_f4 = 0; ((&DAT_0066d3a8)[0] + 0) > _f.local_f4; _f.local_f4++) {
                memcpy((int)(DAT_0066d270 + _f.local_f4 * 0xc), _f.local_f8, _f.local_e0);
                _f.local_f8 += _f.local_e0;
            }
            if (_f.local_4 == 0 && push_window(0) != -1) {
                _f.local_3c0 = 1;
            }
            FUN_005272f0();
            if (_f.local_3c0 != 0) {
                pop_window();
            }
        }
        return;
    case 0x43:
        if (DAT_0071b630 == 0) {
            for (_f.local_f4 = 0; _f.local_f4 < 0x27; _f.local_f4++) {
                cars[_f.local_f4].position = 0x27;
                cars[_f.local_f4].status = 8;
            }
            _f.local_e0 = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
            for (_f.local_f4 = 0; _f.local_f4 < _f.local_e0; _f.local_f4++) {
                _f.local_d8 = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_d8].laps_since_pit = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_d8].lap = *(char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_d8].state = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                cars[_f.local_d8].status = 5;
                cars[_f.local_d8].position = _f.local_f4;
                _f.local_3c4 = (int)(DAT_00662c80 + _f.local_d8 * 0x438 + (cars[_f.local_d8].lap - 1) * 0xc);
                *(short *)(_f.local_3c4 + 2) = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                *(short *)(_f.local_3c4 + 4) = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                *(short *)(_f.local_3c4 + 6) = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                *(short *)(_f.local_3c4 + 8) = *(unsigned char *)(_f.local_f8);
                _f.local_f8++;
                *(short *)(_f.local_3c4 + 8) = *(unsigned char *)(_f.local_f8) << 8 | *(short *)(_f.local_3c4 + 8);
                _f.local_f8++;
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
        _f.local_e0 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_d8 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_f4 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        add_news(_f.local_e0, _f.local_d8, _f.local_f4);
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_news_page) {
            page_context = 0;
            show_all_news(page_choice_1);
        }
        return;
    case 0x52:
        for (_f.local_e0 = 0; _f.local_e0 < 7; _f.local_e0++) {
            *(int *)((char *)&_f.local_3e0 + _f.local_e0 * 4) = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
        }
        play_commentary(_f.local_3e0, _f.local_3dc | 6, _f.local_3d8, _f.local_3d4, _f.local_3d0, _f.local_3cc, _f.local_3c8);
        return;
    case 0x53:
        FUN_004cbc60(_f.local_e4);
        return;
    case 0x54:
        FUN_004cb710(_f.local_e4, _f.local_dc);
        return;
    case 0x55:
        FUN_004cb730(_f.local_e4, _f.local_dc);
        FUN_004cb750();
        return;
    case 0x56:
        _f.local_e0 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        current_year = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        season_number = *(char *)(_f.local_e4);
        _f.local_e4 += 4;
        teams[_f.local_e0].engine = *(char *)(_f.local_e4);
        _f.local_e4 += 4;
        teams[_f.local_e0].cash = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        teams[_f.local_e0].chassis_percent = *(char *)(_f.local_e4);
        _f.local_e4 += 4;
        teams[_f.local_e0].chassis_work_needed = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        teams[_f.local_e0].chassis_work = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        teams[_f.local_e0].chassis_year = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        for (_f.local_f4 = 0; _f.local_f4 < 3; _f.local_f4++) {
            chassis[_f.local_e0][_f.local_f4].engine_fitted = *(char *)(_f.local_e4);
            _f.local_e4 += 4;
            chassis[_f.local_e0][_f.local_f4].season_built = *(int *)(_f.local_e4);
            _f.local_e4 += 4;
        }
        return;
    case 0x57:
        DAT_005ca00c++;
        if (network_players == DAT_005ca00c) {
            close_notice();
            sprintf((int)_f.local_d4, (int)DAT_0071b7cc, (int)game_folder);
            save_or_load(1, (int)_f.local_d4);
            send_file(0xfb, (int)_f.local_d4, 0x58);
        }
        return;
    case 0x5a:
        DAT_005ca004++;
        if (network_players == DAT_005ca004) {
            close_notice();
            sprintf((int)_f.local_d4, (int)DAT_0071b7dc, (int)game_folder);
            save_or_load(1, (int)_f.local_d4);
            send_file(0xfb, (int)_f.local_d4, 0x59);
        }
        return;
    case 0x71:
        DAT_005ca004++;
        if (network_players == DAT_005ca004) {
            close_notice();
            sprintf((int)_f.local_d4, (int)DAT_0071b7ec, (int)game_folder);
            save_or_load(1, (int)_f.local_d4);
            send_file(0xfb, (int)_f.local_d4, 0x70);
        }
        return;
    case 0x68:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        for (_f.local_f4 = 0; _f.local_f4 < 0x13; _f.local_f4++) {
            _f.local_428 = _f.local_f8;
            _f.local_f8++;
            fitted_part(_f.local_e0, _f.local_d8, _f.local_f4, *(unsigned char *)(_f.local_428), 1);
            chassis[_f.local_e0][_f.local_d8].condition[_f.local_f4] = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
        }
        teams[_f.local_e0].cash = *(int *)(_f.local_f8);
        if (((&page_choice_1)[0] + 0) == _f.local_e0 && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            if (DAT_00695f00 == (int)draw_internals_page) {
                FUN_00453b20();
            }
            else {
                if (DAT_00695f00 == (int)draw_externals_page) {
                    FUN_00453a20();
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
        FUN_004e5490();
        FUN_004e5540(_f.local_f8);
        if (DAT_00695f00 == (int)draw_high_scores_page) {
            show_page(0);
        }
        return;
    case 0x6a:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        chassis[_f.local_e0][_f.local_d8].front_wing = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        chassis[_f.local_e0][_f.local_d8].rear_wing = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_car_setup_page && ((&page_choice_1)[0] + 0) == _f.local_e0 && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            FUN_0046aad0();
            show_page(0);
        }
        return;
    case 0x6b:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        cars[_f.local_e0].state = _f.local_d8;
        return;
    case 0x6c:
        _f.local_e0 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        _f.local_d8 = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        chassis[_f.local_e0][_f.local_d8].tyre_pressure = *(int *)(_f.local_e4);
        _f.local_e4 += 4;
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_car_setup_page && ((&page_choice_1)[0] + 0) == _f.local_e0 && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            FUN_0046aad0();
            show_page(0);
        }
        return;
    case 0x6d:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        chassis[_f.local_e0][_f.local_d8].gears = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        for (_f.local_f4 = 0; _f.local_f4 < 7; _f.local_f4++) {
            chassis[_f.local_e0][_f.local_d8].gear_ratio[_f.local_f4] = *(unsigned char *)(_f.local_f8);
            _f.local_f8++;
        }
        if (ui_mode == 0xb && DAT_00695f00 == (int)draw_car_setup_page && ((&page_choice_1)[0] + 0) == _f.local_e0 && ((&page_choice_2)[0] + 0) == _f.local_d8) {
            FUN_0046aad0();
            show_page(0);
        }
        return;
    case 0x6e:
        FUN_004d2150(_f.local_e4);
        return;
    case 0x72:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        teams[_f.local_e0].difficulty = *(char *)(_f.local_f8);
        _f.local_f8++;
        return;
    case 0x76:
        DAT_0071b630 = 1;
        return;
    case 0x77:
        _f.local_e0 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        _f.local_d8 = *(unsigned char *)(_f.local_f8);
        _f.local_f8++;
        for (_f.local_f4 = 0; _f.local_f4 < 6; _f.local_f4++) {
            *(char *)(DAT_0069f978 + _f.local_f4 * 3 + _f.local_e0 * 0xe78 + _f.local_d8) = *(char *)(_f.local_f8);
            _f.local_f8++;
        }
        return;
    case 0x78:
        DAT_0057b294 = 0;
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
        FUN_00504cf0();
        show_career_end_page();
        return;
    case 0x88:
        session_started = *(char *)(_f.local_e4);
        if (session_started != 0 && DAT_00695f00 == (int)draw_start_lights_page) {
            open_race_page();
        }
        return;
    case 0x8b:
        _f.local_e0 = *(short *)(_f.local_f0);
        _f.local_f0 += 2;
        memcpy((int)(DAT_006514e0 + _f.local_e0 * 0xe), _f.local_f0, 0xe);
        return;
    case 0xfc:
    case 0xfe:
        FUN_004d69e0(_f.local_e4);
        return;
    case 0xfd:
        if (network_mode == 0x63 || network_mode == 1) {
            load_backdrop((int)_f.local_1c0, 0);
        }
        else {
            load_backdrop(_f.local_f8, 0);
        }
        save_screen();
        show_page(0);
        return;
    }
}
