// MATCH: exact
// Oracle function at virtual address 0x00464f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00680408;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_00717ae8;
extern unsigned char DAT_00717aec;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int add_panel_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_staff_time_panel(void);
int staff_time_panel_action(void);

void show_staff_time_panel(int param_1)
{
    int title_2;
    int the_title;
    int title;
    DAT_00680408 = param_1;
    if (DAT_00680408 == 0) {
        LoadStringA(app_instance, 0x26ca, &text_buffer, 0xff);
        title_2 = (int)&text_buffer;
        open_panel(title_2, 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    else if (DAT_00680408 == 2) {
        LoadStringA(app_instance, 0x222f, &text_buffer, 0xff);
        the_title = (int)&text_buffer;
        open_panel(the_title, 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    else if (DAT_00680408 == 1) {
        LoadStringA(app_instance, 0x2775, &text_buffer, 0xff);
        title = (int)&text_buffer;
        open_panel(title, 0x140, 0x8c, 0, draw_staff_time_panel, staff_time_panel_action);
    }
    add_panel_buttons(1);
    add_panel_press_hotspot(0, 0xf, 0x46, 0x6e, 0x14);
    add_panel_control(0, &DAT_00717ae8, 0xaa, 0x46, 0, 0x3d, 0, 0, 8);
    add_panel_control(0, &DAT_00717aec, 0x96, 0x46, 0, 0x2d, 0, 0, 0x10);
    show_panel(0);
}
