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
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int draw_panel_title(int param_1);

void draw_team_to_play_panel(void)
{
    int iVar1;

    draw_panel_title(0);
    draw_aligned_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x140,
        panel_y + 0x23, 0xb, 0, 4);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x127e, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_centred_text(iVar1, 0x140, panel_y + 0x41, 0);
}
