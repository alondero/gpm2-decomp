// MATCH: exact
// Oracle function at virtual address 0x0044b5f0.

#include "control.h"

extern int DAT_006973dc;
extern int page_choice_1;
extern int panel_y;
int draw_page_background(char param_1);
int draw_panel_title(int param_1);
int FUN_00446c30(int param_1, int param_2, int param_3, int param_4, unsigned int param_5, int param_6, int param_7);

void draw_link_play_panel(void)
{
    int local_8;

    local_8 = 0;
    draw_page_background(99);
    draw_panel_title(0);
    for (; local_8 < DAT_006973dc; local_8 = local_8 + 1) {
        FUN_00446c30(panel_controls[local_8 + 5].left, local_8 * 0x1e + panel_y + 0x20, 5,
            (&page_choice_1)[0] == local_8, 0x3a9a, local_8, 0);
    }
}
