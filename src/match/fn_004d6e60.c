// MATCH: exact
// Oracle function at virtual address 0x004d6e60.

#include "popup.h"

extern unsigned int tag_player_it;
extern unsigned int _DAT_00719f20;
int draw_tag_names(void);
int draw_tag_player(int player, unsigned char flags);

void __stdcall tag_timer(int param_1, int param_2, int param_3, int param_4)
{
    draw_tag_player(tag_player_it, 1);
    _DAT_00719f20 = 1 - _DAT_00719f20;
    tag_players[tag_player_it].ticks = tag_players[tag_player_it].ticks - 1;
    draw_tag_names(1);
    if (tag_players[tag_player_it].ticks == 0) {
        tag_players[tag_player_it].ticks = 100;
    }
}
