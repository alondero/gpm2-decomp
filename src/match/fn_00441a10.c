// MATCH: exact
// Oracle function at virtual address 0x00441a10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_title(int param_1);
int FUN_00441aa0(int param_1, int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_quality_ratings_panel(void)
{
    int iVar1;

    int local_8;

    draw_panel_title(0);
    frame_controls(2, 0xb, 1);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1203, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, 200, 0x4e, 0);
    for (local_8 = 0; local_8 < 10; local_8 = local_8 + 1) {
        FUN_00441aa0(local_8, 0);
    }
}
