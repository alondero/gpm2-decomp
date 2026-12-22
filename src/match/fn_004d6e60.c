// MATCH: exact
// Oracle function at virtual address 0x004d6e60.

#include "popup.h"

extern unsigned int tag_player_it;
extern unsigned int _DAT_00719f20;
int FUN_004d6340(void);
int FUN_004d64d0(int player, unsigned char param_2);

void __stdcall FUN_004d6e60(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004d64d0(tag_player_it, 1);
    _DAT_00719f20 = 1 - _DAT_00719f20;
    tag_players[tag_player_it].ticks = tag_players[tag_player_it].ticks - 1;
    FUN_004d6340(1);
    if (tag_players[tag_player_it].ticks == 0) {
        tag_players[tag_player_it].ticks = 100;
    }
}
