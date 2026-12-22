// MATCH: exact
// Oracle function at virtual address 0x00446900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_hotspot_key(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
int draw_scenarios_panel(void);
int scenarios_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_scenarios_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    page_choice_1 = 0;
    LoadStringA(app_instance, 0x1266, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x1e0, 0x120, 0, draw_scenarios_panel, scenarios_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        add_panel_hotspot_key(0, 0x14, local_8 * 0x23 + 0x37, 0xa0, 0x20, local_8 + 0x31);
    }
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    show_panel(0);
}
