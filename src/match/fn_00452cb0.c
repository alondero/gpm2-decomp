// MATCH: exact
// Oracle function at virtual address 0x00452cb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_next_engine_panel(void);
int next_engine_panel_action(void);

void show_next_engine_panel(void)
{
    int loop_2;
    int this_keys[16];
    char *the_thirdtext;
    char *the_firsttext;
    char *this_secondtext;

    loop_2 = 0;
    this_keys[0] = 0x31;
    this_keys[1] = 0x32;
    this_keys[2] = 0x33;
    this_keys[3] = 0x34;
    this_keys[4] = 0x35;
    this_keys[5] = 0x36;
    this_keys[6] = 0x37;
    this_keys[7] = 0x38;
    this_keys[8] = 0x71;
    this_keys[9] = 0x77;
    this_keys[10] = 0x65;
    this_keys[0xb] = 0x72;
    this_keys[0xc] = 0x74;
    this_keys[0xd] = 0x79;
    this_keys[0xe] = 0x75;
    this_keys[0xf] = 0x69;
    LoadStringA(app_instance, 0x221f, &text_buffer, 0xff);
    the_firsttext = &text_buffer;
    open_panel(the_firsttext, 0x140, 0x180, 0, draw_next_engine_panel, next_engine_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    this_secondtext = &text_buffer;
    add_panel_control(0, this_secondtext, 0x50, 0x1a9, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    the_thirdtext = &text_buffer;
    add_panel_control(0, the_thirdtext, 0x9a, 0x1a9, 4, 100, 7, 0, 0x5000);
    panel_controls[1].top = panel_controls[1].top + 2;
    panel_controls[1].bottom = panel_controls[1].bottom + 2;
    panel_controls[0].top = panel_controls[0].top + 2;
    panel_controls[0].bottom = panel_controls[0].bottom + 2;
    for (; loop_2 < 0x10; loop_2 = loop_2 + 1) {
        add_panel_hotspot(loop_2, 0x12, loop_2 * 0x12 + 0x32, panel_width - 0x24, 0x10);
        panel_controls[panel_control_count - 1].key = this_keys[loop_2];
    }
    show_panel(0);
}
