// MATCH: exact
// Oracle function at virtual address 0x00502a10.

#include "network.h"
#include "window.h"
#include "team.h"

extern int unused_0;
extern char app_title[];
extern char draw_driver_offer_page[];
extern char draw_staff_offer_page[];
extern char draw_sponsor_zones_page[];
extern char draw_race_page[];
extern char draw_race_announcement_page[];
extern char draw_transport_page[];
extern int network_player;
extern int network_players;
extern char player_random_seeds[];
extern int shared_random_seed;
extern int players_connected;
extern char question_data[];
extern unsigned char session_type;
extern int page_draw;
extern int page_choice_1;
extern unsigned char stages_to_play;
extern char text_buffer[];
extern short player_team;
extern char game_folder[];
extern int main_window;
extern int app_instance;
extern int set_up_new_game();
extern int show_message();
extern int control_is_disabled();
extern int control_is_dimmed();
extern int save_or_load();
extern int swap_player_teams();
extern int send_team_file();
extern int send_file();
extern int start_network_transfer();
extern int send_packet();
extern int notice_is_open();
extern int close_notice();
extern int wait_for_network();
extern int close_timed_notice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void answer_player_question(int param_1, int param_2)
{
    int unread_o;
    int text_3;
    struct {
        int this_data;
        int local_1;
    } the_packet;
    char unused_1[4];
    char this_name[200];
    int i;
    char the_header[16];

    switch (*(int *)(param_1 + 0x10)) {
    case 0:
        *(int *)(param_2) = 1;
        return;
    case 0x1f:
        wait_for_network(0x3e8);
        send_team_file(0xfc, player_team, 0x21);
        wait_for_network(0x3e8);
        return;
    case 0x19:
        send_team_file(0xfc, player_team, 0x10);
        wait_for_network(0x3e8);
        return;
    case 2:
        if (teams[*(int *)(param_1)].control == 1) {
            *(int *)(param_2) = 1;
        }
        else {
            *(int *)(param_2) = 0;
        }
        teams[*(int *)(param_1)].control = 1;
        return;
    case 0x75:
        if (session_type == 0) {
            *(int *)(param_2) = 0;
        }
        else {
            if (notice_is_open() != 0 || control_is_disabled(1) != 0 || control_is_dimmed(1) != 0) {
                if (windows[0].page_draw == (int)draw_race_page && control_is_disabled(1) != 0) {
                    *(int *)(param_2) = 0;
                }
                else {
                    *(int *)(param_2) = 1;
                }
            }
            else {
                *(int *)(param_2) = 0;
            }
        }
        return;
    case 3:
        if (link_players[network_player].is_host == 1) {
            teams[*(int *)(param_1)].control = 1;
            *(int *)(player_random_seeds + *(int *)(param_1 + 4) * 4) = *(int *)(param_1);
            the_packet.local_1 = *(int *)(param_1);
            the_packet.this_data = *(int *)(param_1 + 4);
            send_packet(0x5e, 0, 0xfb, 0, (int)&the_packet.this_data, 8);
            players_connected++;
            if (network_players == players_connected) {
                close_notice();
                for (i = 0; network_players > i; i++) {
                    swap_player_teams(*(int *)(player_random_seeds + i * 4), i);
                    if (shared_random_seed == 0) {
                        shared_random_seed = *(int *)player_random_seeds;
                    }
                }
                set_up_new_game();
                unread_o = 4;
                start_network_transfer(0xfe, 0, (int)the_header, 0);
                sprintf((int)this_name, "%s\\%s", (int)game_folder, "GpGame.mod");
                save_or_load(1, (int)this_name);
                send_file(0xfb, "GpGame.mod", 0x46);
            }
        }
        return;
    case 4:
        close_notice();
        return;
    case 1:
        *(int *)(param_2) = 1;
        *(int *)(param_2 + 0xc) = (int)question_data;
        close_timed_notice();
        return;
    case 0x47:
        *(int *)(param_2) = 0;
        *(int *)(param_2 + 8) = player_team;
        if (*(int *)(param_1) == 8) {
            if (page_draw == (int)draw_driver_offer_page && *(int *)(param_1 + 8) == page_choice_1) {
                *(int *)(param_2) = 1;
            }
        }
        else {
            if (page_draw == (int)draw_staff_offer_page && *(int *)(param_1 + 8) == page_choice_1) {
                *(int *)(param_2) = 1;
            }
        }
        return;
    case 0x4d:
        if (page_draw == (int)draw_sponsor_zones_page) {
            *(int *)(param_2) = 1;
        }
        else {
            *(int *)(param_2) = 0;
        }
        return;
    case 0x32:
        if ((page_draw == (int)draw_race_announcement_page && page_choice_1 == 0) || page_draw == (int)draw_transport_page) {
            *(int *)(param_2) = 1;
            *(int *)(param_2 + 8) = stages_to_play;
        }
        else {
            *(int *)(param_2) = 0;
            LoadStringA(app_instance, 0x3b27, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            show_message(main_window, text_3, app_title, 0);
        }
        return;
    }
}
