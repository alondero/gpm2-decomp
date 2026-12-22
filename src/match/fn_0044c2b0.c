// MATCH: exact
// Oracle function at virtual address 0x0044c2b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int DAT_0055d5c4;
extern int network_player;
extern int page_choice_1;
extern unsigned char DAT_0069cba4;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int main_window;
extern int app_instance;
extern int panel_width;
extern int panel_control_count;
extern int panel_flags;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int FUN_00449fb0(unsigned char param_1);
int FUN_0044c430(void);
int FUN_0044c500(void);
int disable_control(int param_1);
int store_window(int param_1, unsigned int param_2);

void FUN_0044c2b0(void)
{
    int ff;
    int ss;
    int local_8;

    local_8 = 0;
    DAT_0069cba4 = 0xff;
    page_choice_1 = network_player;
    teams[0].control = 0;
    LoadStringA(app_instance, 0x1ac3, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    open_panel(ff, 0x158, 0x140, 0, FUN_0044c430, FUN_0044c500);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    LoadStringA(app_instance, 0x3b23, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    add_panel_control(0, ss, 0x19, 0x10e, 4, 0x6c, 1, 0, 0);
    if (network_player != 0) {
        disable_control(panel_control_count - 1);
    }
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        add_panel_hotspot(local_8, 0x12, local_8 * 0x11 + 0x1e, panel_width - 0x24, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
    BringWindowToTop(main_window);
    if (DAT_0055d5c4 != (HWND)0x0) {
        BringWindowToTop(DAT_0055d5c4);
    }
}
