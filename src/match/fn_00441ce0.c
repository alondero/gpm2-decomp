// MATCH: exact
// Oracle function at virtual address 0x00441ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern unsigned int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern int panel_flags;
extern int chosen_engine;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int draw_choose_engine_panel(void);
int choose_engine_panel_action(void);
int add_customise_buttons(unsigned char buttons);

void show_choose_engine_panel(void)
{
    int title;

    int value_2;

    value_2 = 0;
    LoadStringA(app_instance, 0x11e8, &text_buffer, 0xff);
    title = (int)&text_buffer;
    open_panel(title, 0x109, 0x180, 0, draw_choose_engine_panel, choose_engine_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; value_2 < 0x10; value_2 = value_2 + 1) {
        add_panel_area(value_2, panel_x + 0x12, value_2 * 0x12 + 0x4e,
            panel_x + panel_width - 0x12, value_2 * 0x12 + 0x5f);
    }
    chosen_engine = (unsigned int)teams[page_choice_1].engine;
    show_panel(0);
}
