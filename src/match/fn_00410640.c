// MATCH: exact
// Oracle function at virtual address 0x00410640.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
extern short current_year;
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_page_background(char param_1);
char * FUN_0040f7c0();
int FUN_004108b0();
int sprintf();

void draw_best_team_vote_page(void)
{
#pragma pack(push, 1)
    struct {
        int ii;
        int vv;
        int ff;
        unsigned char local_12c [12];
        unsigned int local_120;
        char local_11c [280];
    } _f;
#pragma pack(pop)

    _f.local_120 = 0;
    draw_page_background(0x5a);
    text_colour = 10;
    LoadStringA(app_instance, 0x241b, &text_buffer, 0xff);
    _f.ff = (int)&text_buffer;
    sprintf(_f.local_11c, _f.ff,
        &team_names + (unsigned int)teams[player_team].name * 0x14, (int)current_year
        );
    draw_centred_text(_f.local_11c, 0x140, 0x191, 8);
    if (FUN_004108b0((int)player_team) >= 9) {
        LoadStringA(app_instance, 0x241d, &text_buffer, 0xff);
        _f.vv = (int)&text_buffer;
        sprintf(_f.local_11c, _f.vv,
            &team_names + (unsigned int)teams[player_team].name * 0x14);
    }
    else {
        LoadStringA(app_instance, 0x241c, &text_buffer, 0xff);
        _f.ii = (int)&text_buffer;
        sprintf(_f.local_11c, _f.ii,
            &team_names + (unsigned int)teams[player_team].name * 0x14,
            FUN_0040f7c0(10 - FUN_004108b0((int)player_team), _f.local_12c));
    }
    draw_centred_text(_f.local_11c, 0x140, 0x1b2, 8);
}
