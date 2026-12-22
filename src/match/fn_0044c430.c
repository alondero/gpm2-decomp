// MATCH: exact
// Oracle function at virtual address 0x0044c430.

#include "team.h"

extern unsigned int page_choice_1;
extern unsigned char DAT_0069cba4;
extern unsigned char team_names;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_panel_title(int param_1);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_link_team_selection_panel(void)
{
    unsigned int local_c;
    unsigned int local_8;

    local_c = 0;
    draw_panel_title(0);
    frame_controls(3, 0xf, 1);
    for (; (int)local_c < 0xd; local_c = local_c + 1) {
        local_8 = 0xb;
        if ((&page_choice_1)[0] == local_c) {
            local_8 = 0xdc;
        }
        if (DAT_0069cba4 == local_c) {
            local_8 = 0xe0;
        }
        draw_panel_text(&team_names + (unsigned int)teams[local_c].name * 0x14, 0x16,
            local_c * 0x11 + 0x1e, 0, local_8);
    }
}
