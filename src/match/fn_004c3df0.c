// MATCH: exact
// Oracle function at virtual address 0x004c3df0.

#include "event.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern int DAT_005ca004;
extern unsigned char event_count;
extern int DAT_005ca00c;
extern unsigned char event_index;
extern int DAT_005ca098;
extern short page_context;
extern int page_choice_1;
extern char race_index[];
extern unsigned char season_number;
extern unsigned short game_options;
extern int control_pictures;
extern short player_team;
extern char game_folder[];
extern int page_subject;
extern int page_button_pictures;
extern int main_window;
extern char DAT_007198cc[];
extern char DAT_007198dc[];
extern int load_file();
extern int show_main_page();
extern int load_team_logo();
extern int show_illegal_car_letter_page();
extern int FUN_0042bf40();
extern int start_time_limit();
extern int show_engine_contract_page();
extern int show_finance_page();
extern int add_to_ledger();
extern int FUN_004a3d60();
extern int FUN_004a3d80();
extern int save_or_load();
extern int play_music();
extern int FUN_004bc0b0();
extern int FUN_004c2ff0();
extern int show_fia_notice_page();
extern int FUN_004c5be0();
extern int FUN_004c8f40();
extern int FUN_004cc4b0();
extern int finish_career();
extern int find_ended_team();
extern int show_contract_expired_panel();
extern int FUN_004d0100();
extern int FUN_004d0140();
extern int FUN_004d2020();
extern int load_new_mail_page();
extern int show_achievement_page();
extern int show_high_scores_page();
extern int show_race_news();
extern int show_all_news();
extern int show_race_results_page();
extern int show_drivers_championship_page();
extern int show_constructors_championship_page();
extern int show_results_roll_page();
extern int show_drivers_podium_page();
extern int show_teams_podium_page();
extern int show_season_end_page();
extern int show_drivers_roll_page();
extern int show_teams_roll_page();
extern int show_calendar_roll_page();
extern int show_spares_contract_page();
extern int show_tyre_contract_page();
extern int show_fuel_contract_page();
extern int show_security_contract_page();
extern int send_file();
extern int send_packet();
extern int show_waiting_notice();
extern int FUN_0050ada0();
__declspec(dllimport) int __stdcall KillTimer(int, int);
extern int sprintf();

void next_event(void)
{
#pragma pack(push, 1)
    struct {
        char local_104[240];
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    event_index++;
    if (event_index >= event_count) {
        player_team = 0;
        load_team_logo();
        if (event_index == 0) {
            _f.local_c = 1;
        }
        else {
            _f.local_c = events[event_index - 1].next;
        }
        page_context = 0;
        switch (_f.local_c) {
        case 1:
            if (network_mode != 0 && network_player != 0) {
            }
            else {
                for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
                    if (teams[_f.local_14].control == 1 && ((unsigned int)teams[_f.local_14].cash <= 0 || season_number == 0xa || (season_number == 3 && teams[0].scenario != 0))) {
                        teams[_f.local_14].control = 5;
                    }
                }
            }
            if (network_mode == 0 && find_ended_team() != -1) {
                finish_career();
            }
            else {
                if (network_mode != 0) {
                }
                else {
                    if (find_ended_team() == -1) {
                        FUN_004a3d60();
                    }
                }
                if (network_mode != 0) {
                    show_waiting_notice();
                    send_packet(0x71, 0, 0xfc, 0, (int)race_index, 1);
                    if (network_mode == 2 && network_player != 0) {
                        KillTimer(main_window, 0x1e);
                    }
                }
            }
            break;
        case 0:
            start_time_limit();
            if (network_mode != 0) {
                player_team = network_player;
            }
            FUN_004d2020();
            show_main_page();
            break;
        case 2:
            FUN_0042bf40();
            page_choice_1 = 0;
            FUN_004a3d80();
            break;
        }
    }
    else {
        player_team = events[event_index].team;
        load_team_logo();
        page_context = 0xa;
        control_pictures = page_button_pictures;
        load_file((int)DAT_007198cc, control_pictures, 0x14a0);
        _f.local_10 = 0;
        if (network_mode != 0 && ((&network_player)[0] + 0) != player_team) {
            _f.local_10 = 1;
        }
        _f.local_8 = events[event_index].kind;
        switch (_f.local_8) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (events[event_index].values[0] == 0x64) {
                if (network_mode != 0 && network_player != 0) {
                }
                else {
                    FUN_004c5be0();
                }
                _f.local_4 = 1;
                if (network_mode != 0 && network_player == 0) {
                    sprintf((int)_f.local_104, (int)DAT_007198dc, (int)game_folder);
                    save_or_load(1, (int)_f.local_104);
                    send_file(0xfb, (int)_f.local_104, 0x41);
                    _f.local_4 = 0;
                    DAT_005ca00c = 0;
                    DAT_005ca004 = 0;
                }
            }
            else {
                if (_f.local_10 != 0 && _f.local_8 == 2) {
                    _f.local_4 = 1;
                }
                else {
                    show_fia_notice_page();
                }
            }
            break;
        case 0xa:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_illegal_car_letter_page(0xa);
            }
            break;
        case 6:
            if ((game_options & 0x40) != 0) {
                show_drivers_championship_page();
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 7:
            if ((game_options & 0x80) != 0) {
                show_constructors_championship_page();
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 8:
            show_race_results_page();
            break;
        case 0xc:
            show_results_roll_page();
            break;
        case 9:
            if (events[event_index].values[0] == 0) {
                if ((game_options & 0x10) != 0) {
                    show_all_news(0);
                }
                else {
                    _f.local_4 = 1;
                }
            }
            else {
                show_race_news();
            }
            break;
        case 0x14:
            if ((game_options & 0x20) != 0) {
                if (_f.local_10 != 0) {
                    _f.local_4 = 1;
                }
                else {
                    load_new_mail_page();
                }
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 0x11:
            if (network_mode != 0 && network_player != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004cc4b0();
                _f.local_4 = 1;
                if (*(short *)race_index == 0) {
                    FUN_004c8f40();
                }
            }
            break;
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
            show_contract_expired_panel();
            break;
        case 0x13:
            page_subject = teams[player_team].engine;
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_engine_contract_page();
            }
            break;
        case 0x12:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_fuel_contract_page();
            }
            break;
        case 0x15:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004d0100();
            }
            break;
        case 0x16:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_tyre_contract_page();
            }
            break;
        case 0x23:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_spares_contract_page();
            }
            break;
        case 0x24:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_security_contract_page();
            }
            break;
        case 0x17:
            show_drivers_podium_page();
            break;
        case 0x18:
            show_teams_podium_page();
            break;
        case 0x1b:
            show_season_end_page();
            for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
                FUN_004c2ff0(_f.local_14);
            }
            break;
        case 0x19:
            show_drivers_roll_page();
            break;
        case 0x1d:
            show_teams_roll_page();
            break;
        case 0x21:
            if (events[event_index].values[0] == 0x64) {
                for (_f.local_c = 0; _f.local_c < 0xd; _f.local_c++) {
                    add_to_ledger(_f.local_c, 1, 0);
                }
                _f.local_4 = 1;
            }
            else {
                if (_f.local_10 != 0) {
                    _f.local_4 = 1;
                }
                else {
                    show_finance_page();
                }
            }
            break;
        case 0x1e:
            show_calendar_roll_page();
            break;
        case 0x1f:
            play_music(0x22, 0);
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                show_achievement_page();
            }
            break;
        case 0x26:
            show_high_scores_page();
            break;
        case 0x64:
            if (network_mode != 0 && network_player != 0) {
            }
            else {
                FUN_004bc0b0();
            }
            if (network_mode != 0) {
                show_waiting_notice();
                FUN_0050ada0();
                send_packet(0x57, 0, 0xfc, 0, (int)race_index, 1);
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 0x22:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004d0140();
            }
            break;
        }
        DAT_005ca098++;
        if (_f.local_4 == 1) {
            next_event();
        }
    }
}
