// MATCH: exact
// Oracle function at virtual address 0x004462c0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char team_names;
extern unsigned char DAT_0069eb30;
extern unsigned char text_buffer;
extern unsigned char DAT_006daf00;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00411410(int param_1, int param_2);
int FUN_00411bf0(unsigned char *param_1);
int strcpy();

void FUN_004462c0(void)
{
    int iVar1;
    int ff;
    int ss;
    char local_68 [100];

    FUN_0040bd30(99);
    FUN_00411410(0x16, 0x122, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x125d, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    iVar1 = draw_text(ff, 0x1c, 0x22, 4);
    strcpy(local_68, &team_names + (unsigned int)DAT_0069eb30 * 0x14);
    FUN_00411bf0(local_68);
    draw_text(local_68, iVar1 + 4, 0x22, 6);
    LoadStringA(app_instance, 0x125e, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    draw_panel_text(ss, 0x1c, 0x50, 0, 0xdc);
    draw_picture(0, 0x10b, 0x8a, 0x20, 0x20, &DAT_006daf00);
}
