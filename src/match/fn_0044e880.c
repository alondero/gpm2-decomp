// MATCH: exact
// Oracle function at virtual address 0x0044e880.

#include "control.h"

extern unsigned int panel_control_count;
extern unsigned char DAT_00717628;
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);

void FUN_0044e880(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5)
{
    add_panel_control(param_1, &DAT_00717628, param_2, param_3, 0, 0, 0, 0, param_5 | 4);
    panel_controls[panel_control_count - 1].right =
        panel_controls[panel_control_count - 1].left + param_4 * 0x20;
    panel_controls[panel_control_count - 1].bottom =
        panel_controls[panel_control_count - 1].top + 0x20;
}
