// MATCH: exact
// Oracle function at virtual address 0x00419220.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
extern unsigned char DAT_00715d68;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_choose_seat_panel(void);
int choose_seat_panel_action(void);

void show_choose_seat_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    open_panel(&DAT_00715d68, 0xb1, 100, 0, draw_choose_seat_panel, choose_seat_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_y = 0x61;
    panel_x = panel_y;
    LoadStringA(app_instance, 0x12f1, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    add_panel_control(0, iVar1, 0x5a, 0x41, 2, 99, 1, 0, 0);
    for (; local_8 < 3; local_8 = local_8 + 1) {
        add_panel_hotspot(local_8, 8, local_8 * 0x10 + 5, 0x8c, 0x10);
    }
    show_panel(0);
}
