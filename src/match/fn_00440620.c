// MATCH: exact
// Oracle function at virtual address 0x00440620.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int panel_x;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_title(int param_1);
int FUN_00440850(int param_1, int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_customise_engine_panel(void)
{
    int local_20[8];

    draw_panel_title(0);
    if (page_choice_2 != 5) {
        frame_controls(2, 2, 1);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x11e9, &text_buffer, 0xff);
    local_20[5] = (int)&text_buffer;
    draw_text(local_20[5], 0x24, (((page_choice_2 == 5) ? -1 : 0) & 0x23) + 0x172, 0);
    if (page_choice_2 == 5) {
        local_20[7] = 0x10;
    }
    else {
        local_20[7] = 0xd;
    }
    for (local_20[6] = 0; local_20[6] < local_20[7] + 0; local_20[6] = local_20[6] + 1) {
        FUN_00440850(local_20[6], 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x11ea, &text_buffer, 0xff);
    local_20[4] = (int)&text_buffer;
    draw_text(local_20[4], 0x24, panel_y + 0x16, 0);
    if (page_choice_2 == 5) {
        LoadStringA(app_instance, 0x11eb, &text_buffer, 0xff);
        local_20[3] = (int)&text_buffer;
        draw_text(local_20[3], panel_x + 200, panel_y + 0x16, 0);
        LoadStringA(app_instance, 0x11ed, &text_buffer, 0xff);
        local_20[2] = (int)&text_buffer;
        draw_text(local_20[2], 0x1a9, panel_y + 0x16, 0);
    }
    else {
        LoadStringA(app_instance, 0x11ec, &text_buffer, 0xff);
        local_20[1] = (int)&text_buffer;
        draw_text(local_20[1], panel_x + 200, panel_y + 0x16, 0);
        LoadStringA(app_instance, 0x11ed, &text_buffer, 0xff);
        local_20[0] = (int)&text_buffer;
        draw_text(local_20[0], 0x145, panel_y + 0x16, 0);
    }
}
