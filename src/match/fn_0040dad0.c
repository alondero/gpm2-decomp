// MATCH: exact
// Oracle function at virtual address 0x0040dad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char stages_to_play;
extern unsigned char tick_cross_pictures;
extern int common_button_pictures;
extern unsigned char text_buffer;
extern int control_pictures;
extern int app_instance;
extern unsigned char DAT_00715958;
extern char s_tickcros_edy_00715948[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_race_stages_panel(void);
int race_stages_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_race_stages_panel(void)
{
    unsigned int title;

    int h;

    h = 0;
    disable_race_menus();
    hide_race_windows();
    control_pictures = common_button_pictures;
    load_file(s_tickcros_edy_00715948, &tick_cross_pictures, 0xdc0);
    LoadStringA(app_instance, 0x12a2, &text_buffer, 0xff);
    title = (int)&text_buffer;
    open_panel(title, 0x1c0, 0x140, 0, draw_race_stages_panel, race_stages_panel_action);
    add_panel_buttons(1);
    for (; h < 5; h = h + 1) {
        add_panel_control(0, &DAT_00715958, 0xb4, h * 0x30 + 0x1e, 0x3c, 0x6d, 0,
            (((int)(unsigned int)stages_to_play >> (unsigned char)h & 1U) != 0 ? 3 : 1), 0);
    }
    show_panel(0);
}
