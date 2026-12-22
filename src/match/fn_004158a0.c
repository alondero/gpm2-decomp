// MATCH: exact
// Oracle function at virtual address 0x004158a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char page_choice_2;
extern char DAT_006b7588;
extern char text_buffer;
extern short player_team;
extern int app_instance;
extern int panel_width;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_driver_new_role_panel(void);
int driver_new_role_panel_action(void);
int find_driver(unsigned int param_1, unsigned int param_2);

void show_driver_new_role_panel(void)
{
    int iVar1;
    int ff;

    DAT_006b7588 = (unsigned char)page_choice_2;
    LoadStringA(app_instance, 0x79, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x100, 0xd8, 0, draw_driver_new_role_panel, driver_new_role_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    add_panel_control(0, ff, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_hotspot(0, 0x11, 0x28, 0xd7, 0x10);
    add_panel_hotspot(0, 0x11, 0x3c, 0xd7, 0x10);
    if (find_driver((int)player_team, 2) != 0) {
        add_panel_hotspot(0, 0x11, 0x50, panel_width - 0x22, 0x10);
    }
    show_panel(0);
}
