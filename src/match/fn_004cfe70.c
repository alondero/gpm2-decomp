// MATCH: exact
// Oracle function at virtual address 0x004cfe70.

#include "event.h"

extern unsigned char event_index;
extern short player_team;
extern unsigned int panel_control;
int close_panel(unsigned char param_1);
int FUN_00419450(int param_1, int param_2, unsigned char param_3);
int FUN_00426e40(unsigned int param_1, int param_2);
int next_event(void);
int contract_expired_panel_action(void);

void vacancy_panel_action(void)
{
    if (panel_control == 0) {
        close_panel(4);
        if (events[(unsigned int)event_index].kind == 17) {
            FUN_00419450((int)player_team, events[(unsigned int)event_index].values[0],
                events[(unsigned int)event_index].values[1]);
        }
        else {
            FUN_00426e40(events[(unsigned int)event_index].kind - 9, (int)player_team);
        }
        next_event();
    }
    else {
        contract_expired_panel_action();
    }
}
