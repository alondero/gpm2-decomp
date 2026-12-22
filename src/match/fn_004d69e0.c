// MATCH: exact
// Oracle function at virtual address 0x004d69e0.

#include "popup.h"

extern int network_players;
extern int tag_player_it;
extern int page_draw;
int show_page(unsigned int flags);
int FUN_004d6290(void);
int FUN_004d62f0(void);
int FUN_004d6460(int player, int redraw);
int FUN_004d64d0(int player, unsigned char param_2);
int FUN_004d6600(void);
int move_tag_player(int player, unsigned int key);
int FUN_004d6d80(void);
int memcpy();

void FUN_004d69e0(int *buffer)
{
    int value;

    if (*buffer == 1) {
        buffer = buffer + 1;
        value = *buffer;
        buffer = buffer + 1;
        FUN_004d6460(value, 1);
        tag_players[value].x = *buffer;
        buffer = buffer + 1;
        tag_players[value].y = *buffer;
        buffer = buffer + 1;
        for (value = 0; (network_players + 0) > value; value = value + 1) {
            FUN_004d64d0(value, 1);
        }
        FUN_004d6d80();
    }
    else if (*buffer == 2) {
        buffer = buffer + 1;
        tag_player_it = *buffer;
        buffer = buffer + 1;
        memcpy(&tag_players[0], buffer, 0x30);
        if (page_draw == FUN_004d62f0) {
            show_page(0);
        }
        else {
            FUN_004d6290();
        }
    }
    else if (*buffer == 3) {
        buffer = buffer + 1;
        value = *buffer;
        buffer = buffer + 1;
        move_tag_player(value, *buffer);
    }
    else if (*buffer == 4) {
        FUN_004d6600();
    }
}
