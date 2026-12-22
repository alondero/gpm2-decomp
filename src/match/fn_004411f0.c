// MATCH: exact
// Oracle function at virtual address 0x004411f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int panel_x;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_title(int param_1);
int FUN_00441290(int param_1, int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_swap_team_panel(void)
{
    int iVar1;

    int local_8;

    draw_panel_title(0);
    frame_controls(2, 0xe, 1);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x11f9, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, panel_x + 0x14, 0x4e, 0);
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00441290(local_8, 0);
    }
}
