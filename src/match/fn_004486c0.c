// MATCH: exact
// Oracle function at virtual address 0x004486c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char team_names;
extern unsigned int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00411340(int param_1);

void FUN_004486c0(void)
{
    int iVar1;

    FUN_00411340(0);
    FUN_0040d810(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x140,
        panel_y + 0x23, 0xb, 0, 4);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x127e, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_centred_text(iVar1, 0x140, panel_y + 0x41, 0);
}
