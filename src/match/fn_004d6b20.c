// MATCH: exact
// Oracle function at virtual address 0x004d6b20.

#include "popup.h"

extern int network_players;
extern int saved_screen;

int tag_player_touches(int player)
{
    int local_1;
    int i;
    int local_4;
    int local_5;
    int local_3;
    int local_c;

    local_3 = tag_players[player].x;
    local_4 = tag_players[player].y;
    for (i = 0; ((&network_players)[0] + 0) > i; i++) {
        if (((&player)[0] + 0) != i) {
            local_1 = tag_players[i].x;
            local_c = tag_players[i].y;
            if (((local_1 + 0) <= local_3 && local_1 + 0x10 >= local_3 && (local_c + 0) <= local_4 && local_c + 0x10 >= local_4) || (local_3 + 0x10 >= local_1 && local_3 + 0x10 <= local_1 + 0x10 && (local_c + 0) <= local_4 && local_c + 0x10 >= local_4) || (local_3 + 0x10 >= local_1 && local_3 + 0x10 <= local_1 + 0x10 && local_4 + 0x10 >= local_c && (local_c + 0x10 + 0) >= local_4 + 0x10) || ((local_1 + 0) <= local_3 && local_1 + 0x10 >= local_3 && local_4 + 0x10 >= local_c && (local_c + 0x10 + 0) >= local_4 + 0x10)) {
                return i + 1;
            }
        }
    }
    local_1 = local_3;
    local_c = local_4;
    for (i = 0; i < 4; i++) {
        local_3 = local_1;
        local_4 = local_c;
        switch (i) {
        case 1:
            local_3 += 0x10;
            break;
        case 2:
            local_4 += 0x10;
            break;
        case 3:
            local_3 += 0x10;
            local_4 += 0x10;
            break;
        }
        local_5 = *(unsigned char *)(local_4 * 0x280 + local_3 + saved_screen);
        if (local_5 > 0xc8) {
            return 5;
        }
        else {
            if (local_5 > 0x80) {
                return 6;
            }
        }
    }
    return 0;
}
