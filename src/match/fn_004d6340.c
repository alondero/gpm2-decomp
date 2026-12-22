// MATCH: exact
// Oracle function at virtual address 0x004d6340.

#include "team.h"

extern int unused_0;
extern int network_player;
extern int network_players;
extern int DAT_005c9490;
extern char team_names[];
extern char text_colour;
extern int draw_text();
extern int show_area();
extern int restore_area();

void FUN_004d6340(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    return;
    _f.local_4 = 0x14;
    _f.local_8 = 0x190;
    restore_area(0, 0x190, 0x27e, 0x26);
    for (_f.local_c = 0; (network_players + 0) > _f.local_c; _f.local_c++) {
        if ((network_player + 0) == _f.local_c) {
            text_colour = 0xe0;
        }
        else {
            text_colour = 0x19;
        }
        draw_text((int)(team_names + teams[_f.local_c].name * 0x14), _f.local_4, _f.local_8, 0);
        if (_f.local_c == DAT_005c9490) {
            draw_text("IT!", _f.local_4 + 0xc8, _f.local_8, 0);
        }
        _f.local_8 += 0x14;
        if (_f.local_c == 1) {
            _f.local_4 = 0x140;
            _f.local_8 = 0x190;
        }
    }
    if (param_1 != 0) {
        show_area(0, 0x190, 0x280, 0x28);
    }
}
