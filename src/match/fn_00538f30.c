// MATCH: exact
// Oracle function at virtual address 0x00538f30.

#include "network.h"

extern int direct_play_host_left;
extern unsigned char enough_players;
extern int own_direct_play_player;
extern int network_player;
extern int network_players;
extern int link_teams_dialog_handle;
extern int link_dialog;
extern char link_team_player[];
extern int show_career_options_page();
extern int add_link_player();
extern int list_link_players();
extern int list_link_teams();
extern int send_direct_play();
extern int stop_link_play();
extern int send_link_packet();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
extern int memcpy();

void direct_play_system_message(int other_message)
{
#pragma pack(push, 1)
    struct {
        int i;
        char data;
        char local_e7;
        char buffer[14];
        int other_message;
        char data_2;
        char pad_1[203];
        int message;
        char pad_2[4];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)*(int *)(other_message)) {
    case 0x103:
        break;
    case 3:
        _f.message = other_message;
        if (network_player == 0) {
            if (network_players < 4 && enough_players == 0) {
                direct_play_host_left = 0;
                add_link_player(_f.message);
            }
            else {
                _f.data_2 = 9;
                direct_play_host_left = 1;
                send_direct_play(own_direct_play_player, *(int *)(_f.message + 8), 1, (int)&_f.data_2, 3);
            }
        }
        return;
    case 5:
    case 0x31:
    case 0x101:
        if (direct_play_host_left != 0) {
            direct_play_host_left = 0;
        }
        else {
            if (enough_players != 0 || *(int *)(other_message) != 5) {
                if (network_player != 0 && *(int *)(other_message) == 5) {
                }
                else {
                    stop_link_play();
                    show_career_options_page();
                }
            }
            else {
                if (network_player == 0) {
                    _f.other_message = other_message;
                    for (_f.i = 0; ((&network_players)[0] + 0) > _f.i; _f.i++) {
                        if (link_players[_f.i].connection == *(int *)(_f.other_message + 8)) {
                            *(char *)(link_team_player + link_players[_f.i].team) = 0x64;
                            _f.data = 7;
                            _f.local_e7 = (char)_f.i;
                            memcpy((int)_f.buffer, (int)link_team_player, 0xe);
                            send_link_packet(0xfb, (int)&_f.data, 0x10);
                            network_players--;
                            for (; (network_players - 1 + 0) > _f.i; _f.i++) {
                                link_players[_f.i] = link_players[_f.i + 1];
                            }
                            list_link_players();
                            list_link_teams(GetDlgItem(link_dialog, 0x3f5));
                            break;
                        }
                    }
                }
                else {
                    PostMessageA(link_teams_dialog_handle, 0x10, 0, 0);
                }
            }
        }
        return;
    case 6:
        ;
    }
}
