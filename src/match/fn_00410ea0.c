// MATCH: exact
// Oracle function at virtual address 0x00410ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006ba6e2;
extern unsigned char text_buffer;
extern unsigned int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int show_panel(unsigned char flags);
int FUN_00407810(unsigned int param_1, unsigned int param_2);
int draw_credits_panel(void);
int credits_panel_action(void);
int FUN_00410f70(unsigned char param_1);
int FUN_004eede0(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_credits_panel(void)
{
    char *title;

    disable_race_menus();
    hide_race_windows();
    DAT_006ba6e2 = 0;
    FUN_004eede0();
    LoadStringA(app_instance, 0x2520, &text_buffer, 0xff);
    title = &text_buffer;
    open_panel(title, 0x11a, 0x130, 0, draw_credits_panel, credits_panel_action);
    add_panel_buttons(1);
    show_panel(0);
    FUN_00410f70(0);
    FUN_00407810(FUN_00410f70, 3000);
}
