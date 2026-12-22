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
extern int events_to_run;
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
extern int load_icon_bar();
extern int start_time_limit();
extern int show_engine_contract_page();
extern int show_finance_page();
extern int add_to_ledger();
extern int announce_next_race();
extern int go_to_race();
extern int save_or_load();
extern int play_music();
extern int start_new_season();
extern int keep_season_history();
extern int show_fia_notice_page();
extern int record_race_result();
extern int FUN_004c8f40();
extern int count_down_driver_contracts();
extern int finish_career();
extern int find_ended_team();
extern int show_contract_expired_panel();
extern int open_buy_parts_page();
extern int buy_missing_chassis();
extern int check_first_team_parts();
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
extern int send_packet_251();
__declspec(dllimport) int __stdcall KillTimer(int, int);
extern int sprintf();

void next_event(void)
{
    int the_kind;
    int local_8;
    int other_team;
    char the_name[240];
    int local_1;
    int local_9;

    local_8 = 0;
    event_index++;
    if (event_index >= event_count) {
        player_team = 0;
        load_team_logo();
        if (event_index == 0) {
            local_9 = 1;
        }
        else {
            local_9 = events[event_index - 1].next;
        }
        page_context = 0;
        switch (local_9) {
        case 1:
            if (network_mode != 0 && network_player != 0) {
            }
            else {
                for (other_team = 0; other_team < 0xd; other_team++) {
                    if (teams[other_team].control == 1 && ((unsigned int)teams[other_team].cash <= 0 || season_number == 0xa || (season_number == 3 && teams[0].scenario != 0))) {
                        teams[other_team].control = 5;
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
                        announce_next_race();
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
            check_first_team_parts();
            show_main_page();
            break;
        case 2:
            load_icon_bar();
            page_choice_1 = 0;
            go_to_race();
            break;
        }
    }
    else {
        player_team = events[event_index].team;
        load_team_logo();
        page_context = 0xa;
        control_pictures = page_button_pictures;
        load_file((int)DAT_007198cc, control_pictures, 0x14a0);
        local_1 = 0;
        if (network_mode != 0 && (network_player + 0) != player_team) {
            local_1 = 1;
        }
        the_kind = events[event_index].kind;
        switch (the_kind) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (events[event_index].values[0] == 0x64) {
                if (network_mode != 0 && network_player != 0) {
                }
                else {
                    record_race_result();
                }
                local_8 = 1;
                if (network_mode != 0 && network_player == 0) {
                    sprintf((int)the_name, (int)DAT_007198dc, (int)game_folder);
                    save_or_load(1, (int)the_name);
                    send_file(0xfb, (int)the_name, 0x41);
                    local_8 = 0;
                    DAT_005ca00c = 0;
                    DAT_005ca004 = 0;
                }
            }
            else {
                if (local_1 != 0 && the_kind == 2) {
                    local_8 = 1;
                }
                else {
                    show_fia_notice_page();
                }
            }
            break;
        case 0xa:
            if (local_1 != 0) {
                local_8 = 1;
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
                local_8 = 1;
            }
            break;
        case 7:
            if ((game_options & 0x80) != 0) {
                show_constructors_championship_page();
            }
            else {
                local_8 = 1;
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
                    local_8 = 1;
                }
            }
            else {
                show_race_news();
            }
            break;
        case 0x14:
            if ((game_options & 0x20) != 0) {
                if (local_1 != 0) {
                    local_8 = 1;
                }
                else {
                    load_new_mail_page();
                }
            }
            else {
                local_8 = 1;
            }
            break;
        case 0x11:
            if (network_mode != 0 && network_player != 0) {
                local_8 = 1;
            }
            else {
                count_down_driver_contracts();
                local_8 = 1;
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
            if (local_1 != 0) {
                local_8 = 1;
            }
            else {
                show_engine_contract_page();
            }
            break;
        case 0x12:
            if (local_1 != 0) {
                local_8 = 1;
            }
            else {
                show_fuel_contract_page();
            }
            break;
        case 0x15:
            if (local_1 != 0) {
                local_8 = 1;
            }
            else {
                open_buy_parts_page();
            }
            break;
        case 0x16:
            if (local_1 != 0) {
                local_8 = 1;
            }
            else {
                show_tyre_contract_page();
            }
            break;
        case 0x23:
            if (local_1 != 0) {
                local_8 = 1;
            }
            else {
                show_spares_contract_page();
            }
            break;
        case 0x24:
            if (local_1 != 0) {
                local_8 = 1;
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
            for (other_team = 0; other_team < 0xd; other_team++) {
                keep_season_history(other_team);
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
                for (local_9 = 0; local_9 < 0xd; local_9++) {
                    add_to_ledger(local_9, 1, 0);
                }
                local_8 = 1;
            }
            else {
                if (local_1 != 0) {
                    local_8 = 1;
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
            if (local_1 != 0) {
                local_8 = 1;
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
                start_new_season();
            }
            if (network_mode != 0) {
                show_waiting_notice();
                send_packet_251();
                send_packet(0x57, 0, 0xfc, 0, (int)race_index, 1);
            }
            else {
                local_8 = 1;
            }
            break;
        case 0x22:
            if (local_1 != 0) {
                local_8 = 1;
            }
            else {
                buy_missing_chassis();
            }
            break;
        }
        events_to_run++;
        if (local_8 == 1) {
            next_event();
        }
    }
}
