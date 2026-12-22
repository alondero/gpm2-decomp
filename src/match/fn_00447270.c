// MATCH: exact
// Oracle function at virtual address 0x00447270.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c99c;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00447270(int param_1)
{
    int iVar1;

    text_colour = 0xdc;
    FUN_00409ad0(0x1d, 0x33, 0x14a, 0x10, 0x400);
    LoadStringA(app_instance, DAT_0069c99c + 0x3b34, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, 0x1d, 0x33, 0);
    if (param_1 != 0) {
        show_area(0x1d, 0x33, 0x14a, 0x10);
    }
}
