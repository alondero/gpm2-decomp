// MATCH: exact
// Oracle function at virtual address 0x00449390.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern char s_custom_pcx_00717380[];
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
int draw_customise_drivers_panel(void);
int customise_drivers_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_customise_drivers_panel(void)
{
    struct {
        int title;
        int y;
        int dead;
        int y1;
        int y2;
        int y3;
    } f;

    f.y = 0x40;
    f.dead = f.y + 0xd2;
    f.y1 = 0xb4;
    f.y2 = 0x140;
    f.y3 = 0x1cc;
    page_choice_2 = 0;
    page_choice_3 = 0;
    load_backdrop(s_custom_pcx_00717380, 0x14);
    LoadStringA(app_instance, 0x242f, &text_buffer, 0xff);
    f.title = (int)&text_buffer;
    open_panel(f.title, 0x260, 0x168, 0, draw_customise_drivers_panel, customise_drivers_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    add_customise_buttons(1);
    add_panel_hotspot(1, f.y1 - panel_x, f.y, 0x88, 0xd0);
    add_panel_hotspot(1, f.y2 - panel_x, f.y, 0x88, 0xd0);
    add_panel_hotspot(2, f.y3 - panel_x, f.y, 0x88, 0xd0);
    show_panel(0);
}
