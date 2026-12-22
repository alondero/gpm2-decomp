// MATCH: exact
// Oracle function at virtual address 0x00441ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern int panel_flags;
extern int _DAT_0069c8c8;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_panel(unsigned char param_1);
int draw_choose_engine_panel(void);
int choose_engine_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_choose_engine_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    LoadStringA(app_instance, 0x11e8, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x109, 0x180, 0, draw_choose_engine_panel, choose_engine_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; local_8 < 0x10; local_8 = local_8 + 1) {
        add_panel_area(local_8, panel_x + 0x12, local_8 * 0x12 + 0x4e,
            (&panel_x)[0] + panel_width - 0x12, local_8 * 0x12 + 0x5f);
    }
    _DAT_0069c8c8 = (unsigned int)teams[page_choice_1].engine;
    show_panel(0);
}
