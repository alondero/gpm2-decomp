// MATCH: exact
// Oracle function at virtual address 0x004d6190.

#include "popup.h"

extern int network_players;
extern int network_mode;
extern int tag_player_it;
int send_tag_players(void);
int show_tag_page(void);
int memcpy();
int rand();

void start_tag_game(void)
{
    unsigned int local_12;
    unsigned int local_8;
    unsigned int local_5;
    unsigned int local_18;
    unsigned int local_14;
    unsigned int local_9;
    unsigned int local_1;
    unsigned int local_3;
    unsigned int local_4;
    unsigned int local_2;
    unsigned int buffer_o;
    unsigned int local_6;

    buffer_o = 0x14;
    local_6 = 0x14;
    local_5 = 100;
    local_4 = 0x25c;
    local_3 = 0x14;
    local_2 = 100;
    local_1 = 0x14;
    local_18 = 0x19e;
    local_14 = 100;
    local_9 = 0x25c;
    local_12 = 0x19e;
    local_8 = 100;
    tag_player_it = (rand() * network_players) / 0x7fff;
    memcpy(&tag_players[0], &buffer_o, 0x30);
    if (network_mode != 0) {
        send_tag_players();
    }
    else {
        show_tag_page();
    }
}
