// MATCH: exact
// Oracle function at virtual address 0x004066f0.

#include "control.h"

extern unsigned int panel_control_count;
extern unsigned char DAT_007152d0;
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);

void add_panel_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5)
{
    add_panel_control(param_1, &DAT_007152d0, param_2, param_3, 0, 0, 0, 0, 4);
    panel_controls[panel_control_count - 1].left = param_2;
    panel_controls[panel_control_count - 1].top = param_3;
    panel_controls[panel_control_count - 1].right = param_4;
    panel_controls[panel_control_count - 1].bottom = param_5;
}
