// MATCH: exact
// Oracle function at virtual address 0x00444ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s_mtcstrip_pcx_00717288[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int save_screen(void);
int FUN_004452f0(int param_1);

void FUN_00444ce0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_0040bd30(0x2d);
    save_screen();
    FUN_00411d80(s_mtcstrip_pcx_00717288, 0x24);
    for (; local_8 < 0xb; local_8 = local_8 + 1) {
        FUN_004452f0(local_8);
    }
    text_colour = 10;
    LoadStringA(app_instance, 0x1248, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, 10, 3, 7);
}
