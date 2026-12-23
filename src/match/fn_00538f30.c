// MATCH: exact
// Oracle function at virtual address 0x00538f30.

#include "network.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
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
    char unused_1[4];
    int the_message;
    struct {
        char data;
        char counter;
        char buffer[14];
    } this_packet;
    int other_message_4;
    char data[204];
    int n;

    switch ((unsigned int)*(int *)(other_message)) {
    case 0x103:
        break;
    case 3:
        the_message = other_message;
        if (network_player == 0) {
            if (network_players < 4 && enough_players == 0) {
                direct_play_host_left = 0;
                add_link_player(the_message);
            }
            else {
                data[0] = 9;
                direct_play_host_left = 1;
                send_direct_play(own_direct_play_player, *(int *)(the_message + 8), 1, (int)data, 3);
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
                    other_message_4 = other_message;
                    for (n = 0; network_players > n; n++) {
                        if (link_players[n].connection == *(int *)(other_message_4 + 8)) {
                            *(char *)(link_team_player + link_players[n].team) = 0x64;
                            this_packet.data = 7;
                            this_packet.counter = (char)n;
                            memcpy((int)this_packet.buffer, (int)link_team_player, 0xe);
                            send_link_packet(0xfb, (int)&this_packet.data, 0x10);
                            network_players--;
                            for (; (network_players - 1) > n; n++) {
                                link_players[n] = link_players[n + 1];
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
