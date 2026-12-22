// MATCH: exact
// Oracle function at virtual address 0x00441060.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"

extern int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int _DAT_00697430;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_panel(unsigned char param_1);
int draw_swap_team_panel(void);
int swap_team_panel_action(void);
int add_customise_buttons(unsigned char param_1);

void show_swap_team_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    switch(page_choice_2) {
    case 1:
        _DAT_00697430 = (int)(char)designers[page_choice_3].team;
        break;
    case 2:
        _DAT_00697430 = (int)(char)engineers[page_choice_3].team;
        break;
    case 3:
        _DAT_00697430 = (int)(char)mechanics[page_choice_3].team;
        break;
    case 4:
        _DAT_00697430 = (int)(char)commercial_managers[page_choice_3].team;
        break;
    }
    LoadStringA(app_instance, 0x11f8, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    open_panel(iVar1, 0xfc, 0x168, 8, draw_swap_team_panel, swap_team_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        add_panel_area(local_8, panel_x + 0x14, local_8 * 0x12 + 100, panel_x + 0x96,
            local_8 * 0x12 + 0x74);
    }
    show_panel(0);
}
