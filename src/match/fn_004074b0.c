// MATCH: exact
// Oracle function at virtual address 0x004074b0.

#include "control.h"

extern char DAT_006e575c;
extern int panel_control_count;
char FUN_00403630(unsigned int param_1, int param_2, unsigned int param_3, int param_4);

int FUN_004074b0(void)
{
    int index;

    for (index = 0; panel_control_count > (index + 0); index = index + 1) {
        if (FUN_00403630(panel_controls[index].left, panel_controls[index].top,
            panel_controls[index].right,
            panel_controls[index].bottom) == 1) {
            if (((((&DAT_006e575c)[index * 0x40] & 1) == 1) == 0)) {
                return index;
            }
        }
    skip_hit_body:
        ;
    }
    return 9999;
}
