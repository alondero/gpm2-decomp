// MATCH: exact
// Oracle function at virtual address 0x0043d340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_panel_title(int param_1);

void draw_customise_game_panel(void)
{
    int iVar1;

    draw_panel_title(0);
    LoadStringA(app_instance, 0x1178, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_panel_text(iVar1, 0x14, 0x23, 0, 0xdc);
}
