// MATCH: exact
// Oracle function at virtual address 0x0044e800.

#include "control.h"

extern unsigned int control_count;
extern unsigned char DAT_00717624;
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);

void add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height)
{
    add_control(value, &DAT_00717624, x, y, 0, 0, 0, 0, 4);
    page_controls[control_count - 1].right =
        page_controls[control_count - 1].left + width;
    page_controls[control_count - 1].bottom =
        page_controls[control_count - 1].top + height;
}
