// MATCH: exact
// Oracle function at virtual address 0x004534a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern int panel_y;
extern unsigned char text_buffer;
extern int DAT_006e8b04;
extern int panel_x;
extern int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int show_panel(unsigned char param_1);
int FUN_00453530(void);
int FUN_00453760(void);

void FUN_004534a0(void)
{
    int local_8[2];

    local_8[1] = 0;
    DAT_0068040c = DAT_006e8b04;
    LoadStringA(app_instance, 0x242c, &text_buffer, 0xff);
    local_8[0] = (int)&text_buffer;
    open_panel(local_8[0], 0x140, 0xdc, 0, FUN_00453530, FUN_00453760);
    panel_x = 0x10e;
    panel_y = 0xd8;
    add_panel_buttons(0x10);
    show_panel(0);
}
