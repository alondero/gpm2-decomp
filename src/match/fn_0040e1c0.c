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
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_sound_options_panel(void);
int sound_options_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_sound_options_panel(int param_1)
{
    int title;

    DAT_006ba640 = param_1;
    control_pictures = common_button_pictures;
    disable_race_menus();
    hide_race_windows();
    LoadStringA(app_instance, 0x12b6, &text_buffer, 0xff);
    title = (int)&text_buffer;
    open_panel(title, 0x180, 0xc0, 0, draw_sound_options_panel, sound_options_panel_action);
    add_panel_buttons(1);
    add_panel_control(0, &DAT_00715970, 0xb4, 0x1e, 0x3c, 0x6d, 0, (game_options & 1) * 2 + 1, 0);
    add_panel_control(0, &DAT_00715974, 0xb4, 0x4e, 0x3c, 0x6d, 0, (game_options & 2) + 1, 0);
    add_panel_control(0, &DAT_00715978, 0xb4, 0x7e, 0x3c, 0x6d, 0, ((game_options & 0x100) >> 7) + 1, 0);
    show_panel(0);
}
