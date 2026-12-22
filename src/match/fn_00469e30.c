// MATCH: exact
// Oracle function at virtual address 0x00469e30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern int app_instance;
extern unsigned int panel_width;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_swap_car_panel(void);
int swap_car_panel_action(void);

void show_swap_car_panel(void)
{
    int iVar1;
    int ff;

    LoadStringA(app_instance, 0x3ae1, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x100, 0xd8, 0, draw_swap_car_panel, swap_car_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    add_panel_control(0, ff, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_hotspot(0, 0x11, 0x28, panel_width - 0x22, 0x10);
    add_panel_hotspot(0, 0x11, 0x3c, panel_width - 0x22, 0x10);
    add_panel_hotspot(0, 0x11, 0x50, panel_width - 0x22, 0x10);
    show_panel(0);
}
