// MATCH: exact
// Oracle function at virtual address 0x005391f0.

#include "network.h"

extern char enough_players;
extern int session_details;
extern int own_direct_play_player;
extern char network_player[];
extern int network_players;
extern char DAT_00589f00[];
extern char DAT_00589f1c[];
extern int DAT_0069c8b4;
extern int link_dialog;
extern char link_team_player[];
extern char difficulty_choice;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_0071eb24[];
extern char DAT_0071eb58[];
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
#pragma pack(push, 1)
    struct {
        int format;
        char pad_1[4];
        int local_1a8;
        char pad_2[200];
        int team;
        char data;
        char local_d7;
        char local_d6;
        char pad_3[5];
        int buffer;
        char text[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.buffer = packet;
    switch (*(unsigned char *)(packet)) {
    case 1:
        return;
    case 9:
        set_cursor(0x7f00);
        release_input();
        _f.local_4 = read_session_details();
        if (_f.local_4 >= 0) {
            LoadStringA(app_instance, 0x3e98, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf((int)_f.text, _f.format, *(int *)(session_details + 0x30));
            show_message(main_window, (int)_f.text, "Grand Prix Manager 2", 0);
        }
        stop_link_play();
        return;
    case 4:
        _f.buffer++;
        _f.local_1a8 = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        _f.team = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        if (*(unsigned char *)(link_team_player + _f.team) >= 0x64) {
            *(char *)(link_team_player + _f.team) = (char)_f.local_1a8;
            *(char *)(link_team_player + link_players[_f.local_1a8].team) = 0x64;
            link_players[_f.local_1a8].team = (char)_f.team;
        }
        else {
            _f.team = link_players[_f.local_1a8].team;
        }
        send_link_teams();
        list_link_players();
        list_link_teams(GetDlgItem(link_dialog, 0x3f5));
        return;
    case 2:
        _f.buffer++;
        network_players = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        memcpy((int)link_team_player, _f.buffer, 0xe);
        list_link_teams(GetDlgItem(DAT_0069c8b4, 0x3f5));
        sprintf((int)_f.text, "dplay data: num=%d", network_players);
        no_action((int)_f.text);
        return;
    case 7:
        _f.buffer++;
        _f.team = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        if (((&*(int *)network_player)[0] + 0) > _f.team) {
            (*(int *)network_player)--;
            link_players[*(int *)network_player] = link_players[*(int *)network_player + 1];
        }
        memcpy((int)link_team_player, _f.buffer, 0xe);
        list_link_teams(GetDlgItem(DAT_0069c8b4, 0x3f5));
        return;
    case 3:
        _f.buffer++;
        _f.team = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        *(int *)network_player = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        sprintf((int)_f.text, (int)DAT_0071eb24, network_players);
        no_action((int)_f.text);
        link_players[*(int *)network_player].team = (char)_f.team;
        link_players[*(int *)network_player].difficulty = difficulty_choice;
        link_players[*(int *)network_player].connection = own_direct_play_player;
        link_players[*(int *)network_player].is_host = 0;
        sprintf((int)_f.text, "index=%d\tid=%ld", *(int *)network_player, own_direct_play_player);
        no_action((int)_f.text);
        memcpy((int)link_team_player, _f.buffer, 0xe);
        _f.buffer += 0xe;
        *(int *)DAT_00589f1c = *(int *)(_f.buffer);
        release_input();
        set_cursor(0x7f00);
        _f.data = 6;
        _f.local_d7 = *(char *)network_player;
        _f.local_d6 = difficulty_choice;
        send_link_packet(0xfc, (int)&_f.data, 3);
        show_link_teams_dialog();
        return;
    case 8:
        no_action("DP_MSG_NET_MACHINE rcv'd");
        _f.buffer++;
        network_players = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        sprintf((int)_f.text, (int)DAT_0071eb58, network_players);
        no_action((int)_f.text);
        _f.team = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        memcpy((int)DAT_00589f00, _f.buffer, 0x88);
        PostMessageA(DAT_0069c8b4, 0x10, 0, 0);
        create_chat_window();
        enough_players = 1;
        if (_f.team == 2) {
            show_waiting_notice();
        }
        return;
    case 6:
        _f.buffer++;
        _f.team = *(unsigned char *)(_f.buffer);
        _f.buffer++;
        link_players[_f.team].difficulty = *(char *)(_f.buffer);
        _f.buffer++;
        no_action("Diff rcv");
        return;
    default:
        _f.buffer++;
        link_event(_f.buffer, _f.buffer + 0x12);
        return;
    }
}
