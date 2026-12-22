// MATCH: exact
// Oracle function at virtual address 0x00452ae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int frame_controls(int param_1, int param_2, unsigned int param_3);
int FUN_00452f10(unsigned int param_1, int param_2);

void draw_engine_suppliers_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    frame_controls(2, 0x11, 1);
    LoadStringA(app_instance, 0x17a3, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_panel_text(iVar1, 0x14, 0x1e, 0, 0xdc);
    for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_00452f10(local_8, 0);
    }
}
