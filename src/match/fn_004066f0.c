// MATCH: exact
// Oracle function at virtual address 0x004066f0.

#include "control.h"

extern unsigned int panel_control_count;
extern unsigned char DAT_007152d0;
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);

void add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right,
    unsigned int bottom)
{
    add_panel_control(value, &DAT_007152d0, left, top, 0, 0, 0, 0, 4);
    panel_controls[panel_control_count - 1].left = left;
    panel_controls[panel_control_count - 1].top = top;
    panel_controls[panel_control_count - 1].right = right;
    panel_controls[panel_control_count - 1].bottom = bottom;
}
