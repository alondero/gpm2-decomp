// MATCH: exact
// Oracle function at virtual address 0x004cf3d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "event.h"
#include "driver.h"

extern unsigned char event_index;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int show_panel(unsigned char param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int next_event(void);
int draw_contract_expired_panel(void);
int contract_expired_panel_action(void);

void show_contract_expired_panel(void)
{
    int iVar1;
    int ff;

    iVar1 = find_driver((int)player_team, events[(unsigned int)event_index].values[1]) - 1;
    if ((events[(unsigned int)event_index].kind == 17) &&
        ((iVar1 < 0 || ((int)drivers[iVar1].contract_races_left > 0)))) {
        next_event();
    }
    else {
        LoadStringA(app_instance, 0x1b6c, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        open_panel(ff, 0x1e0, 0x100, 0, draw_contract_expired_panel, contract_expired_panel_action);
        add_panel_buttons(1);
        show_panel(0);
    }
}
