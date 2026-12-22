// MATCH: exact
// Oracle function at virtual address 0x0044e880.

#include "control.h"

extern unsigned int panel_control_count;
extern unsigned char DAT_00717628;
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);

void FUN_0044e880(unsigned int value, unsigned int x, unsigned int y, int param_4, unsigned int param_5)
{
    add_panel_control(value, &DAT_00717628, x, y, 0, 0, 0, 0, param_5 | 4);
    panel_controls[panel_control_count - 1].right =
        panel_controls[panel_control_count - 1].left + param_4 * 0x20;
    panel_controls[panel_control_count - 1].bottom =
        panel_controls[panel_control_count - 1].top + 0x20;
}
