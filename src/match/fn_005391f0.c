// MATCH: exact
// Oracle function at virtual address 0x005391f0.

#include "network.h"

extern char app_title[];
extern char enough_players;
extern int session_details;
extern int own_direct_play_player;
extern char network_player[];
extern int network_players;
extern int link_teams_dialog_handle;
extern int link_dialog;
extern char link_team_player[];
extern char difficulty_choice;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int list_link_players();
extern int send_link_teams();
extern int list_link_teams();
extern int show_link_teams_dialog();
extern int show_message();
extern int create_chat_window();
extern int link_event();
extern int show_waiting_notice();
extern int no_action();
extern int set_cursor();
extern int release_input();
extern int read_session_details();
extern int stop_link_play();
extern int send_link_packet();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void receive_link_packet(int packet)
{
    int this_format;
    char unused_17[4];
    int local_1a8;
    char unused_16[200];
    int team_3;
    struct {
        char data;
        char local_d7;
        char difficulty_choice;
        char pad_3[5];
    } packet_3;
    struct {
        int buffer;
        char text[200];
    } packet_2;
    int local_8;

    packet_2.buffer = packet;
    switch (*(unsigned char *)(packet)) {
    case 1:
        return;
    case 9:
        set_cursor(0x7f00);
        release_input();
        local_8 = read_session_details();
        if (local_8 >= 0) {
            LoadStringA(app_instance, 0x3e98, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf((int)packet_2.text, this_format, *(int *)(session_details + 0x30));
            show_message(main_window, (int)packet_2.text, app_title, 0);
        }
        stop_link_play();
        return;
    case 4:
        packet_2.buffer++;
        local_1a8 = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        team_3 = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        if (*(unsigned char *)(link_team_player + team_3) >= 0x64) {
            *(char *)(link_team_player + team_3) = (char)local_1a8;
            *(char *)(link_team_player + link_players[local_1a8].team) = 0x64;
            link_players[local_1a8].team = (char)team_3;
        }
        else {
            team_3 = link_players[local_1a8].team;
        }
        send_link_teams();
        list_link_players();
        list_link_teams(GetDlgItem(link_dialog, 0x3f5));
        return;
    case 2:
        packet_2.buffer++;
        network_players = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        memcpy((int)link_team_player, packet_2.buffer, 0xe);
        list_link_teams(GetDlgItem(link_teams_dialog_handle, 0x3f5));
        sprintf((int)packet_2.text, "dplay data: num=%d", network_players);
        no_action((int)packet_2.text);
        return;
    case 7:
        packet_2.buffer++;
        team_3 = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        if (((&*(int *)network_player)[0]) > team_3) {
            (*(int *)network_player)--;
            link_players[*(int *)network_player] = link_players[*(int *)network_player + 1];
        }
        memcpy((int)link_team_player, packet_2.buffer, 0xe);
        list_link_teams(GetDlgItem(link_teams_dialog_handle, 0x3f5));
        return;
    case 3:
        packet_2.buffer++;
        team_3 = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        *(int *)network_player = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        sprintf((int)packet_2.text, "num=%d", network_players);
        no_action((int)packet_2.text);
        link_players[*(int *)network_player].team = (char)team_3;
        link_players[*(int *)network_player].difficulty = difficulty_choice;
        link_players[*(int *)network_player].connection = own_direct_play_player;
        link_players[*(int *)network_player].is_host = 0;
        sprintf((int)packet_2.text, "index=%d\tid=%ld", *(int *)network_player, own_direct_play_player);
        no_action((int)packet_2.text);
        memcpy((int)link_team_player, packet_2.buffer, 0xe);
        packet_2.buffer += 0xe;
        link_players[0].connection = *(int *)(packet_2.buffer);
        release_input();
        set_cursor(0x7f00);
        packet_3.data = 6;
        packet_3.local_d7 = *(char *)network_player;
        packet_3.difficulty_choice = difficulty_choice;
        send_link_packet(0xfc, (int)&packet_3.data, 3);
        show_link_teams_dialog();
        return;
    case 8:
        no_action("DP_MSG_NET_MACHINE rcv'd");
        packet_2.buffer++;
        network_players = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        sprintf((int)packet_2.text, "num=%d", network_players);
        no_action((int)packet_2.text);
        team_3 = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        memcpy((int)link_players, packet_2.buffer, 0x88);
        PostMessageA(link_teams_dialog_handle, 0x10, 0, 0);
        create_chat_window();
        enough_players = 1;
        if (team_3 == 2) {
            show_waiting_notice();
        }
        return;
    case 6:
        packet_2.buffer++;
        team_3 = *(unsigned char *)(packet_2.buffer);
        packet_2.buffer++;
        link_players[team_3].difficulty = *(char *)(packet_2.buffer);
        packet_2.buffer++;
        no_action("Diff rcv");
        return;
    default:
        packet_2.buffer++;
        link_event(packet_2.buffer, packet_2.buffer + 0x12);
        return;
    }
}
