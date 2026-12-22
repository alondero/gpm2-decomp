// MATCH: exact
// STUCK: clamp sequence stays in eax across both ifs (documented asm-shape pattern)
// Oracle function at virtual address 0x004653a0.

#include "control.h"
#include "team.h"

extern unsigned int DAT_00680408;
extern char unsaved_changes;
extern int mouse_x;
extern short player_team;
extern int panel_control;
int close_panel(int param_1);
int refresh_panel();
int draw_staff_time_panel(void);

void staff_time_panel_action(void)
{
    short *psVar2;

    psVar2 = (short *)(&teams[player_team].line_share[DAT_00680408]);
    switch(panel_control) {
    case 0:
        close_panel(0);
        break;
    case 1:
        *psVar2 = (panel_controls[1].right - mouse_x) - 10;
        break;
    case 2:
        (*psVar2)--;
        break;
    case 3:
        (*psVar2)++;
        break;
    }
    if (panel_control != 0) {
        *psVar2 = ((*psVar2 < 100 ? *psVar2 : 100) > 0) ?
            (*psVar2 < 100 ? *psVar2 : 100) : 0;
        unsaved_changes = 1;
        draw_staff_time_panel();
        refresh_panel();
    }
}
