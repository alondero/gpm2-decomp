// MATCH: exact
// Oracle function at virtual address 0x0043f4c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int panel_x;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_panel_title(int param_1);

void draw_driver_history_panel(void)
{
    int local_8;
    char *pcVar1;
    char *pcVar2;

    local_8 = 0;
    draw_panel_title(0);
    LoadStringA(app_instance, 0x11b3, &text_buffer, 0xff);
    pcVar1 = &text_buffer;
    draw_panel_text(pcVar1, 0x14, 0x23, 0, 0xdc);
    text_colour = 0xdc;
    for (; local_8 < 7; local_8 = local_8 + 1) {
        LoadStringA(app_instance, local_8 + 0x3ae7, &text_buffer, 0xff);
        pcVar2 = &text_buffer;
        draw_text(pcVar2, panel_x + 0x14, local_8 * 0x19 + panel_y + 0x3c, 0);
    }
}
