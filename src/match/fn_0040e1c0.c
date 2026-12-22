// MATCH: exact
// Oracle function at virtual address 0x0040e1c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short game_options;
extern int DAT_006ba640;
extern int common_button_pictures;
extern unsigned char text_buffer;
extern int control_pictures;
extern int app_instance;
extern unsigned char DAT_00715970;
extern unsigned char DAT_00715974;
extern unsigned char DAT_00715978;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int FUN_0040e2d0(void);
int FUN_0040e390(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0040e1c0(int param_1)
{
    int iVar1;

    DAT_006ba640 = param_1;
    control_pictures = common_button_pictures;
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(app_instance, 0x12b6, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x180, 0xc0, 0, FUN_0040e2d0, FUN_0040e390);
    add_panel_buttons(1);
    add_panel_control(0, &DAT_00715970, 0xb4, 0x1e, 0x3c, 0x6d, 0, (game_options & 1) * 2 + 1, 0);
    add_panel_control(0, &DAT_00715974, 0xb4, 0x4e, 0x3c, 0x6d, 0, (game_options & 2) + 1, 0);
    add_panel_control(0, &DAT_00715978, 0xb4, 0x7e, 0x3c, 0x6d, 0, ((game_options & 0x100) >> 7) + 1, 0);
    show_panel(0);
}
