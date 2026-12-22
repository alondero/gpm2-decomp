// MATCH: exact
// Oracle function at virtual address 0x0047bb50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int show_panel(unsigned char param_1);
int FUN_0047bbc0(void);
int FUN_0047c640(void);

void FUN_0047bb50(void)
{
    int iVar1;

    LoadStringA(app_instance, 0x18b0, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x1c4, 0x13a, 0, FUN_0047bbc0, FUN_0047c640);
    add_panel_buttons(1);
    show_panel(0);
}
