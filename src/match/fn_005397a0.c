// MATCH: exact
// Oracle function at virtual address 0x005397a0.

#include "network.h"

extern int own_direct_play_player;
int send_direct_play();

int send_link_packet(int target, int data, int size)
{
    int result_a;
    int mm;

    switch (target) {
    case 0xfc:
        mm = link_players[0].connection;
        break;
    case 0xfb:
        mm = 0;
        break;
    }
    result_a = send_direct_play(own_direct_play_player, mm, 1, data, size);
    if (result_a < 0) {
        return 0;
    }
    return 1;
}
