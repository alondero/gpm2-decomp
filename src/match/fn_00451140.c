// MATCH: exact
// Oracle function at virtual address 0x00451140.

#include "control.h"

extern int icon_bar_pictures;
extern int control_count;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);

void FUN_00451140(void)
{
    int local_c;
    int local_8;

    local_8 = 0;
scan:
    local_8 = local_8 + 1;
    if (page_controls[local_8].value < 100) goto scan;
    local_c = 0;
    for (; ((local_c < 10 && (local_8 < control_count))); local_c = local_c + 1) {
        if (page_controls[local_8].value < 100) break;
        draw_picture(page_controls[local_8].pressed_picture,
            page_controls[local_8].left,
            page_controls[local_8].top, 0x14, 0x14, icon_bar_pictures);
        local_8 = local_8 + 1;
    }
}
