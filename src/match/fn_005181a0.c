// MATCH: exact
// Oracle function at virtual address 0x005181a0.

#include "window.h"

extern int network_mode;
extern char DAT_006510d0;
extern int DAT_0071be78;
int draw_race_page();
int FUN_00517340();
void tv_report_panel_action();

void FUN_005181a0()
{
    if (network_mode != 0 && (windows[0].page_draw != (int)draw_race_page || DAT_0071be78 != 0)) {
    } else {
        if (FUN_00517340() == 0) {
            DAT_006510d0 = 1;
            tv_report_panel_action();
        }
    }
}
