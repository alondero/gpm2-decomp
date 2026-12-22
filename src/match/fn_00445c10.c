// MATCH: exact
// Oracle function at virtual address 0x00445c10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0069c994;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00445c10(void)
{
    int iVar1;
    int iVar2;

    FUN_00409ad0(panel_x + 0x14, panel_y + 0x20, 400, 0xf, 0x400);
    if (DAT_0069c994 == 0) {
        LoadStringA(app_instance, 0x1250, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        draw_panel_text(iVar1, 0x14, 0x20, 0, 0xdc);
    }
    else {
        LoadStringA(app_instance, 0x1251, &text_buffer, 0xff);
        iVar2 = (int)&text_buffer;
        draw_panel_text(iVar2, 0x14, 0x20, 0, 0xdc);
    }
    show_area(panel_x + 0x14, panel_y + 0x20, 400, 0xf);
}
