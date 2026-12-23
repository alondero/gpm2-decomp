// MATCH: exact
// Oracle function at virtual address 0x004d66d0.

#include "popup.h"

extern int tag_player_it;
extern int tag_player_touches();
extern int pass_tag();
extern int send_packet();

void move_tag_player(int player, int key)
{
    struct {
        int this_data;
        int player_2;
        int local_2;
        int local_1;
        char unused_1[4];
    } the_packet;
    int local_9;
    int local_3;
    int x_a;
    int local_12;
    int y;

    local_3 = 8;
    x_a = tag_players[player].x;
    local_12 = x_a;
    y = tag_players[player].y;
    local_9 = y;
    the_packet.this_data = 0;
    the_packet.player_2 = player;
    switch (key) {
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x61:
    case 0x64:
    case 0x67:
        if (x_a > local_3) {
            x_a -= local_3;
            the_packet.this_data = 1;
        }
        break;
    case 0x21:
    case 0x22:
    case 0x27:
    case 0x63:
    case 0x66:
    case 0x69:
        if (x_a + local_3 < 0x26c) {
            x_a += local_3;
            the_packet.this_data = 1;
        }
        break;
    }
    switch (key) {
    case 0x21:
    case 0x24:
    case 0x26:
    case 0x67:
    case 0x68:
    case 0x69:
        if (y > local_3) {
            y -= local_3;
            the_packet.this_data = 1;
        }
        else {
            the_packet.this_data = 0;
        }
        break;
    case 0x22:
    case 0x23:
    case 0x28:
    case 0x61:
    case 0x62:
    case 0x63:
        if (y + local_3 < 0x17c) {
            y += local_3;
            the_packet.this_data = 1;
        }
        else {
            the_packet.this_data = 0;
        }
        break;
    }
    tag_players[player].x = x_a;
    tag_players[player].y = y;
    if (the_packet.this_data == 1 && tag_player_touches(player) != 6) {
        tag_players[player].x = local_12;
        tag_players[player].y = local_9;
        the_packet.local_2 = x_a;
        the_packet.local_1 = y;
        player = tag_player_it;
        pass_tag();
        if (player == tag_player_it && the_packet.this_data == 1) {
            send_packet(0xfe, 0, 0xfb, 0, (int)&the_packet.this_data, 0x14);
        }
    }
    else {
        tag_players[player].x = local_12;
        tag_players[player].y = local_9;
    }
}
