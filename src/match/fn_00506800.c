// MATCH: exact
// Oracle function at virtual address 0x00506800.

#include "network_state.h"


#pragma pack(push, 1)
struct player_record {
    char data[34];
};
#pragma pack(pop)

extern struct player_record link_players[];

int remove_link_player(int player)
{
    int i;

    if (network.players <= player) {
        return -1;
    }
    for (i = player; network.players > i; i++) {
        link_players[i] = link_players[i + 1];
        if (i + 1 == network.player) {
            network.player--;
        }
    }
    if (player == 0) {
        link_players[0].data[0] = 1;
    }
}
