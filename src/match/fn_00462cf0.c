// MATCH: exact
// Oracle function at virtual address 0x00462cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern char unsaved_changes;
extern int mouse_x;
extern short player_team;
extern char ui_mode;
extern unsigned int panel_control;
extern int active_control;
int advance_game(char param_1);
int icon_bar_action(void);
int FUN_00453950(void);
int FUN_00462c10(int param_1);

void car_design_page_action(void)
{
    short *mm;
    int pp;
    int jj;

    mm = (short *)(teams[player_team].line_share);
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_00453950();
        break;
    case 2:
        if (0 < *mm) {
            (*mm)--;
            unsaved_changes = 1;
        }
        FUN_00462c10(1);
        break;
    case 3:
        if (*mm < 100) {
            (*mm)++;
            unsaved_changes = 1;
        }
        FUN_00462c10(1);
        break;
    case 4:
        pp = mouse_x - 0x14;
        *mm = 100 - max(0, min(pp, 100));
        unsaved_changes = 1;
        FUN_00462c10(1);
        break;
    default:
        if (ui_mode == '\n') {
            jj = panel_controls[panel_control].value;
        }
        else {
            jj = page_controls[active_control].value;
        }
        if (jj >= 100) {
            icon_bar_action();
        }
        break;
    }
}
