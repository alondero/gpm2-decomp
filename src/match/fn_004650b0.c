// MATCH: exact
// Oracle function at virtual address 0x004650b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int DAT_00680408;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int DAT_006e5764;
extern int DAT_006e5768;
extern int app_instance;
extern char s__d____00717af0[];
extern char s__d____00717af8[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int sprintf();

void FUN_004650b0(void)
{
    struct {
        int ww;
        int jj;
        int mm;
        int pp;
        int tt;
        int gg;
        unsigned int uVar1;
        char local_10[12];
    } s;

    FUN_00409ad0(0xad, 0x52, 0x126, 0x23, 0x600);
    if (DAT_00680408 == 0) {
        LoadStringA(app_instance, 0x26cb, &text_buffer, 0xff);
        s.gg = (int)&text_buffer;
        s.uVar1 = draw_panel_text(s.gg, 0x14, 0x1e, 0, 0xdc);
    }
    else if (DAT_00680408 == 1) {
        LoadStringA(app_instance, 0x2776, &text_buffer, 0xff);
        s.tt = (int)&text_buffer;
        s.uVar1 = draw_panel_text(s.tt, 0x14, 0x1e, 0, 0xdc);
    }
    else {
        LoadStringA(app_instance, 0x2230, &text_buffer, 0xff);
        s.pp = (int)&text_buffer;
        s.uVar1 = draw_panel_text(s.pp, 0x14, 0x1e, 0, 0xdc);
    }
    text_colour = 0xb;
    sprintf(s.local_10, s__d____00717af0,
        100 - teams[player_team].line_share[DAT_00680408].overall);
    s.uVar1 = draw_text(s.local_10, s.uVar1, panel_y + 0x1e, 0);
    text_colour = -0x24;
    LoadStringA(app_instance, 0x2231, &text_buffer, 0xff);
    s.mm = (int)&text_buffer;
    s.uVar1 = draw_text(s.mm, s.uVar1, panel_y + 0x1e, 0);
    LoadStringA(app_instance, 0x2232, &text_buffer, 0xff);
    s.jj = (int)&text_buffer;
    s.uVar1 = draw_panel_text(s.jj, 0x14, 0x2e, 0, (int)text_colour);
    text_colour = 0xb;
    sprintf(s.local_10, s__d____00717af8,
        (int)teams[player_team].line_share[DAT_00680408].overall);
    s.uVar1 = draw_text(s.local_10, s.uVar1, panel_y + 0x2e, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2233, &text_buffer, 0xff);
    s.ww = (int)&text_buffer;
    s.uVar1 = draw_text(s.ww, s.uVar1, panel_y + 0x2e, 0);
    FUN_00476150(DAT_006e5764, DAT_006e5768, 0x66, 0x14,
        100 - teams[player_team].line_share[DAT_00680408].overall, 100, 4);
}
