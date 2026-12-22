// MATCH: exact
// Oracle function at virtual address 0x00441df0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int DAT_006e57a4;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int FUN_00441e90(int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00441df0(void)
{
    int iVar1;

    int local_8;

    FUN_0040bd30(99);
    FUN_00411340(0);
    FUN_0044ad40(2, 0x11, 1);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x120d, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, DAT_006e57a4, 0x38, 0);
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_00441e90(local_8, 0);
    }
}
