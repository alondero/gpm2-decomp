// MATCH: exact
// Oracle function at virtual address 0x0044ea10.

#include "control.h"

extern unsigned int control_count;
extern unsigned char DAT_00717630;
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);

void FUN_0044ea10(unsigned int value, unsigned int x, unsigned int y, unsigned int param_4,
    unsigned int param_5)
{
    add_control(value, &DAT_00717630, x, y, 0, 0, 0, 0, 4);
    page_controls[control_count - 1].left = x;
    page_controls[control_count - 1].top = y;
    page_controls[control_count - 1].right = param_4;
    page_controls[control_count - 1].bottom = param_5;
}
