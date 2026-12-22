// MATCH: exact
// Oracle function at virtual address 0x00416b90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern unsigned char team_names;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned int panel_y;
extern unsigned int panel_x;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int FUN_00445cf0(unsigned int team, int param_2, int seat, unsigned char param_4, int param_5, char redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00416b90(int team, int param_2)
{
    struct {
        unsigned int local_18;
        int count;
        int team;
        int colour;
        int y;
    } s;

    s.y = 0x41;
    s.team = 0;
    s.count = 0;
    if (param_2 != 0) {
        s.colour = 0xdc;
        s.local_18 = 0xdc;
    }
    else {
        s.colour = 0xdc;
        s.local_18 = 0xb;
    }
    for (; s.team < team + 0; s.team = s.team + 1) {
        if (teams[s.team].control != 2) {
            s.y = s.y + 0x10;
            s.count = s.count + 1;
        }
    }
    draw_panel_text(&team_names + (unsigned int)teams[s.team].name * 0x14, 0x14, s.y, 0,
        s.colour);
    FUN_00445cf0(team, s.count, 0, s.local_18, 0xffffffe2, 0);
    FUN_00445cf0(team, s.count, 1, s.local_18, 0xffffffe2, 0);
    FUN_00445cf0(team, s.count, 2, s.local_18, 0xffffffe2, 0);
    show_area(panel_x + 0x14, panel_y * 1 + s.y, 600, 0x10);
}
