// MATCH: exact
// Oracle function at virtual address 0x004499a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_006973e0;
extern int page_choice_1;
extern int panel_y;
extern char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
extern short _DAT_00716256;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_hotspot_key(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
int draw_difficulty_panel(void);
int difficulty_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_difficulty_panel(unsigned int param_1)
{
    int iVar1;

    int local_8;

    DAT_006973e0 = param_1;
    page_choice_1 = (int)_DAT_00716256;
    LoadStringA(app_instance, 0x3b0f, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0x118, 0x140, 0, draw_difficulty_panel, difficulty_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0x22;
    panel_y = 0x53;
    add_customise_buttons(2);
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        add_panel_hotspot_key(local_8, 0, local_8 * 0x20 + 0x1e, 0xc0, 0x1c, local_8 + 0x31);
    }
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    show_panel(0);
}
