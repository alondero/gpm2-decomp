// MATCH: exact
// Oracle function at virtual address 0x0040dea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short game_options;
extern int common_button_pictures;
extern unsigned char text_buffer;
extern int control_pictures;
extern int app_instance;
extern unsigned char DAT_0071596c;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int draw_race_news_options_panel(void);
int race_news_options_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_race_news_options_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    disable_race_menus();
    hide_race_windows();
    control_pictures = common_button_pictures;
    LoadStringA(app_instance, 0x12ac, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x180, 0x100, 0, draw_race_news_options_panel, race_news_options_panel_action);
    add_panel_buttons(1);
    for (; local_8 < 4; local_8 = local_8 + 1) {
        add_panel_control(0, &DAT_0071596c, 0xb4, local_8 * 0x30 + 0x1e, 0x3c, 0x6d, 0,
            (((int)(unsigned int)game_options >> (local_8 + 4)) & 1) == 0 ? 1 : 3, 0);
    }
    show_panel(0);
}
