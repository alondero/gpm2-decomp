// MATCH: exact
// Oracle function at virtual address 0x004192f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int panel_height;
extern unsigned int app_instance;
extern unsigned int panel_width;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_004192f0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_00427b70(panel_x, panel_y, panel_width, panel_height, 0x1e);
    FUN_00407de0(panel_x, panel_y, panel_width + panel_x, panel_height + panel_y, 10,
        10, 0);
    for (; local_8 < 3; local_8 = local_8 + 1) {
        LoadStringA(app_instance, local_8 + 0x134, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        draw_panel_text(iVar1, 8, local_8 * 0x10 + 5, 0, 0xdc);
    }
}
