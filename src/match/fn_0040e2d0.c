// MATCH: exact
// Oracle function at virtual address 0x0040e2d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);

void draw_sound_options_panel(void)
{
    int iVar1;
    int ff;
    int ss;

    LoadStringA(app_instance, 0x12b7, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_panel_text(iVar1, 0x14, 0x28, 0, 0xdc);
    LoadStringA(app_instance, 0x2439, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    draw_panel_text(ff, 0x14, 0x58, 0, 0xdc);
    LoadStringA(app_instance, 0x3b13, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    draw_panel_text(ss, 0x14, 0x88, 0, 0xdc);
}
