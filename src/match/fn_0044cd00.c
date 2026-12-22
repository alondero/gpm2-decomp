// MATCH: exact
// Oracle function at virtual address 0x0044cd00.

#include "network.h"

extern int network_player;
extern char network_players[];
extern int DAT_0069c8c0;
extern char link_team_player[];
extern int list_link_players();
extern int send_link_teams();
extern int list_link_teams();
extern int no_action();
extern int send_direct_play();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();

int add_link_player(int message)
{
    char the_data[24];
    int this_buffer;
    char the_text[200];
    int i;

    for (i = 0; i < 0xe; i++) {
        if (*(unsigned char *)(link_team_player + i) >= 0x64) {
            *(char *)(link_team_player + i) = *(char *)network_players;
            break;
        }
    }
    this_buffer = (int)the_data;
    *(char *)(this_buffer) = 3;
    this_buffer++;
    *(char *)(this_buffer) = (char)i;
    this_buffer++;
    *(char *)(this_buffer) = *(char *)network_players;
    this_buffer++;
    memcpy(this_buffer, (int)link_team_player, 0xe);
    this_buffer += 0xe;
    *(int *)(this_buffer) = link_players[network_player].connection;
    this_buffer += 4;
    list_link_teams(GetDlgItem(DAT_0069c8c0, 0x3f5));
    sprintf((int)the_text, "sending DP_MSG_INITIAL_TEAM to %d", *(int *)network_players);
    no_action((int)the_text);
    send_direct_play(link_players[network_player].connection, *(int *)(message + 8), 1, (int)the_data, 0x16);
    link_players[*(int *)network_players].team = (char)i;
    link_players[*(int *)network_players].connection = *(int *)(message + 8);
    strcpy((int)(link_players[*(int *)network_players].name), *(int *)(message + 0x20));
    (*(int *)network_players)++;
    send_link_teams();
    list_link_players();
    return 1;
}
