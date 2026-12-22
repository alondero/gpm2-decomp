// MATCH: exact
// Oracle function at virtual address 0x004d6340.

#include "team.h"

extern int unused_0;
extern int network_player;
extern int network_players;
extern int tag_player_it;
extern char team_names[];
extern char text_colour;
extern int draw_text();
extern int show_area();
extern int restore_area();

void draw_tag_names(int redraw)
{
#pragma pack(push, 1)
    struct {
        int team;
        int y;
        int x;
    } _f;
#pragma pack(pop)

    return;
    _f.x = 0x14;
    _f.y = 0x190;
    restore_area(0, 0x190, 0x27e, 0x26);
    for (_f.team = 0; (network_players + 0) > _f.team; _f.team++) {
        if ((network_player + 0) == _f.team) {
            text_colour = 0xe0;
        }
        else {
            text_colour = 0x19;
        }
        draw_text((int)(team_names + teams[_f.team].name * 0x14), _f.x, _f.y, 0);
        if (_f.team == tag_player_it) {
            draw_text("IT!", _f.x + 0xc8, _f.y, 0);
        }
        _f.y += 0x14;
        if (_f.team == 1) {
            _f.x = 0x140;
            _f.y = 0x190;
        }
    }
    if (redraw != 0) {
        show_area(0, 0x190, 0x280, 0x28);
    }
}
