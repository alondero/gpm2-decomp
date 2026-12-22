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
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_driver_new_role_panel(void);
int driver_new_role_panel_action(void);
int find_driver(unsigned int team, unsigned int seat);

void show_driver_new_role_panel(void)
{
    int title;
    int label;

    DAT_006b7588 = (unsigned char)page_choice_2;
    LoadStringA(app_instance, 0x79, &text_buffer, 0xff);
    title = (int)&text_buffer;
    open_panel(title, 0x100, 0xd8, 0, draw_driver_new_role_panel, driver_new_role_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    label = (int)&text_buffer;
    add_panel_control(0, label, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_hotspot(0, 0x11, 0x28, 0xd7, 0x10);
    add_panel_hotspot(0, 0x11, 0x3c, 0xd7, 0x10);
    if (find_driver((int)player_team, 2) != 0) {
        add_panel_hotspot(0, 0x11, 0x50, panel_width - 0x22, 0x10);
    }
    show_panel(0);
}
