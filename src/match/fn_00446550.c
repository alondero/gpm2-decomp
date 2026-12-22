// MATCH: exact
// Oracle function at virtual address 0x00446550.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069c8b8;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_width;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int FUN_004449a0(int param_1);
int draw_select_team_panel(void);
int select_team_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_select_team_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    DAT_0069c8b8 = FUN_004449a0(0);
    LoadStringA(app_instance, 0x1260, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x120, 0x140, 0, draw_select_team_panel, select_team_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        add_panel_hotspot(0, 0x11, local_8 * 0x10 + 0x20, panel_width - 0x22, 0x10);
    }
    show_panel(0);
}
